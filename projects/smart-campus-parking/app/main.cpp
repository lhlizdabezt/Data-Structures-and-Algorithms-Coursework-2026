#include "domain/Models.hpp"
#include "domain/Types.hpp"
#include "evidence/DemoEvidence.hpp"
#include "io/DataLoader.hpp"
#include "services/ParkingSystem.hpp"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using parking::CheckInResult;
using parking::CheckInStatus;
using parking::ParkingSystem;
using parking::Timestamp;
using parking::UserRole;
using parking::VehicleRequest;
using parking::VehicleType;
using parking::Zone;

std::string joinPath(const std::string& directory, const std::string& file) {
    if (directory.empty() || directory.back() == '/') {
        return directory + file;
    }
    return directory + '/' + file;
}

void loadSystem(ParkingSystem& system, const std::string& dataDirectory) {
    system.loadMap(joinPath(dataDirectory, "nodes.csv"),
                   joinPath(dataDirectory, "edges.csv"));
    system.loadFeePolicy(joinPath(dataDirectory, "fees.cfg"));
}

std::string moneyText(parking::Money value) {
    std::string digits = std::to_string(value);
    for (int index = static_cast<int>(digits.size()) - 3; index > 0; index -= 3) {
        digits.insert(static_cast<std::size_t>(index), ".");
    }
    return digits + " VND";
}

void printRoute(const parking::RouteResult& route) {
    if (!route.found) {
        std::cout << "  No route was found.\n";
        return;
    }
    std::cout << "  " << route.algorithm << ": ";
    for (std::size_t index = 0; index < route.path.size(); ++index) {
        if (index != 0) {
            std::cout << " -> ";
        }
        std::cout << route.path[index];
    }
    std::cout << " (" << route.totalDistance << " m)\n";
}

void printCheckIn(const VehicleRequest& request, const CheckInResult& result) {
    std::cout << "[" << request.cardId << " / " << request.plate << "] "
              << parking::toString(result.status) << " - " << result.message << '\n';
    if (result.status == CheckInStatus::Parked) {
        std::cout << "  Parking slot: " << result.slotId
                  << (result.overflow ? " (LECTURER-ZONE OVERFLOW)" : "") << '\n';
        printRoute(result.route);
    } else if (result.status == CheckInStatus::Queued) {
        std::cout << "  Queue position: " << result.queuePosition << '\n';
    } else if (result.relocation.has_value()) {
        const parking::RelocationPlan& plan = *result.relocation;
        std::cout << "  Plan: " << plan.planId << ", relocate "
                  << plan.targetStudentPlate << " from " << plan.targetSlotId << '\n';
        std::cout << "  Temporary removal order (Stack push): ";
        for (const auto& blocker : plan.temporaryRemovalOrder) {
            std::cout << blocker.slotId << ' ';
        }
        std::cout << "\n  Restoration order (Stack pop): ";
        for (const auto& blocker : plan.restoreOrder) {
            std::cout << blocker.slotId << ' ';
        }
        std::cout << '\n';
    }
}

VehicleRequest request(std::string card,
                       std::string plate,
                       UserRole role,
                       VehicleType type,
                       Timestamp time) {
    return VehicleRequest{std::move(card),
                          std::move(plate),
                          role,
                          type,
                          "GATE_A",
                          time,
                          0};
}

void requireHealthy(const ParkingSystem& system, const std::string& step) {
    const std::vector<std::string> errors = system.validateInvariants();
    if (!errors.empty()) {
        std::cerr << "Invariant failure after " << step << ":\n";
        for (const std::string& error : errors) {
            std::cerr << "  - " << error << '\n';
        }
        throw std::runtime_error("The demo stopped because an invariant was violated");
    }
}

int runDemo(const std::string& dataDirectory) {
    ParkingSystem system;
    loadSystem(system, dataDirectory);
    const Timestamp start = parking::parseDateTime("2026-07-16 08:00:00");

    std::cout << "\n========== SMART CAMPUS PARKING - ADVANCED DEMO ==========\n";
    std::cout << "\n1) BFS and Dijkstra on a weighted graph\n";
    const auto bfs = system.graph().bfsToNearestSlot(
        "GATE_A", Zone::Lecturer, VehicleType::Motorcycle);
    const auto dijkstra = system.graph().shortestPathToNearestSlot(
        "GATE_A", Zone::Lecturer, VehicleType::Motorcycle);
    printRoute(bfs);
    printRoute(dijkstra);
    std::cout << "  Finding: BFS uses fewer edges, while Dijkstra finds the shorter route.\n";

    std::cout << "\n2) Fill both zones and create student overflow sessions\n";
    std::vector<VehicleRequest> arrivals = {
        request("GV001", "51-F1.888.01", UserRole::Lecturer, VehicleType::Motorcycle, start),
        request("GV002", "51-F1.888.02", UserRole::Lecturer, VehicleType::Motorcycle, start + 60),
        request("SV001", "59-Y2.222.01", UserRole::Student, VehicleType::Motorcycle, start + 120),
        request("SV002", "60-B3.333.02", UserRole::Student, VehicleType::Motorcycle, start + 180),
        request("SV003", "59-X1.123.55", UserRole::Student, VehicleType::Motorcycle, start + 240),
        request("SV-OVER", "59-X1.123.45", UserRole::Student, VehicleType::Motorcycle, start + 300),
        request("SV-OVER2", "59-X1.123.46", UserRole::Student, VehicleType::Motorcycle, start + 330),
        request("SV-WAIT", "59-X1.123.47", UserRole::Student, VehicleType::Motorcycle, start + 360)};
    for (VehicleRequest& arrival : arrivals) {
        const CheckInResult result = system.checkIn(arrival);
        printCheckIn(arrival, result);
    }
    const auto hashLookup = system.findSession("SV-OVER");
    if (hashLookup.has_value()) {
        std::cout << "  Hash lookup card=SV-OVER -> plate=" << hashLookup->plate
                  << ", slot=" << hashLookup->slotId << '\n';
    }
    requireHealthy(system, "check-in and queue processing");

    std::cout << "\n3) Lecturer arrival: Min-Heap selects the earliest overflow vehicle; Stack builds the plan\n";
    VehicleRequest lecturer = request(
        "GV003", "51-F1.888.03", UserRole::Lecturer, VehicleType::Motorcycle, start + 420);
    const CheckInResult lecturerResult = system.checkIn(lecturer);
    printCheckIn(lecturer, lecturerResult);
    if (!lecturerResult.relocation.has_value()) {
        throw std::runtime_error("The demo expected a relocation plan");
    }

    const parking::RelocationResult moved =
        system.confirmRelocation(lecturerResult.relocation->planId, start + 430);
    std::cout << "  Confirm " << lecturerResult.relocation->planId << ": "
              << moved.message << '\n';
    printRoute(moved.lecturerRoute);
    requireHealthy(system, "relocation confirmation");

    std::cout << "\n4) Noisy camera OCR and top-three fuzzy search (Levenshtein)\n";
    const std::vector<parking::CameraReading> readings =
        parking::DataLoader::loadCameraReadings(joinPath(dataDirectory, "camera_logs.csv"));
    const std::string noisyPlate = readings.empty() ? "59-X1.123.4S"
                                                     : readings.front().recognizedPlate;
    std::cout << "  Camera: " << noisyPlate
              << " -> normalized: " << parking::normalizePlate(noisyPlate) << '\n';
    const std::vector<parking::PlateMatch> matches = system.fuzzySearch(noisyPlate, 3);
    for (std::size_t index = 0; index < matches.size(); ++index) {
        std::cout << "  " << index + 1 << ". " << matches[index].plate
                  << " | distance=" << matches[index].editDistance
                  << " | similarity=" << std::fixed << std::setprecision(1)
                  << matches[index].similarity * 100.0 << "%"
                  << " | slot=" << matches[index].slotId << '\n';
    }

    std::cout << "\n5) Check-out: holding vehicles are admitted before the waiting queue\n";
    const auto firstOut = system.checkOut("SV001", start + 120 + 61 * 60);
    std::cout << "  SV001: " << firstOut.message << ", " << firstOut.parkedMinutes
              << " minutes, fee=" << moneyText(firstOut.fee) << '\n';
    for (const auto& admission : firstOut.automaticAdmissions) {
        std::cout << "  Automatically assigned " << admission.slotId << " to " << admission.cardId
                  << (admission.fromHolding ? " (from holding)" : " (from queue)") << '\n';
    }

    const auto secondOut = system.checkOut("SV002", start + 180 + 62 * 60);
    std::cout << "  SV002: " << secondOut.message << ", fee="
              << moneyText(secondOut.fee) << '\n';
    for (const auto& admission : secondOut.automaticAdmissions) {
        std::cout << "  Automatically assigned " << admission.slotId << " to " << admission.cardId
                  << (admission.fromHolding ? " (from holding)" : " (from queue)") << '\n';
    }
    requireHealthy(system, "check-out and automatic admission");

    const parking::ParkingStatistics stats = system.statistics();
    std::cout << "\n6) Final state summary\n"
              << "  Slots: " << stats.occupiedSlots << '/' << stats.totalSlots << " occupied\n"
              << "  Active sessions: " << stats.activeSessions << '\n'
              << "  Holding: " << stats.holdingVehicles << '\n'
              << "  Waiting: " << stats.waitingVehicles << '\n'
              << "  Invariant: PASS\n"
              << "============================================================\n";
    return EXIT_SUCCESS;
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

Timestamp readTime(const std::string& prompt) {
    const std::string value = readLine(prompt + " [blank = current time]: ");
    if (parking::trim(value).empty()) {
        return static_cast<Timestamp>(
            std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()));
    }
    return parking::parseDateTime(value);
}

void showStatus(const ParkingSystem& system) {
    const auto stats = system.statistics();
    std::cout << "Total slots: " << stats.totalSlots << ", occupied: " << stats.occupiedSlots
              << ", active: " << stats.activeSessions << ", holding: "
              << stats.holdingVehicles << ", Queue: " << stats.waitingVehicles << "\n";
    for (const auto& session : system.activeSessions()) {
        std::cout << "  " << session.cardId << " | " << session.plate << " | "
                  << parking::toString(session.role) << " | "
                  << parking::toString(session.status) << " | "
                  << (session.slotId.empty() ? "HOLDING" : session.slotId)
                  << (session.overflow ? " | OVERFLOW" : "") << '\n';
    }
}

int runInteractive(const std::string& dataDirectory) {
    ParkingSystem system;
    loadSystem(system, dataDirectory);

    while (true) {
        std::cout << "\n========== SMART CAMPUS PARKING ==========\n"
                  << "1. Check in\n2. Check out\n3. Fuzzy license-plate search\n"
                  << "4. Read camera logs and find the top three matches\n5. Show status\n"
                  << "6. Confirm relocation\n7. Compare BFS and Dijkstra\n"
                  << "8. Show history\n9. Validate invariants\n0. Exit\n";
        const std::string choice = readLine("Select: ");
        try {
            if (choice == "0") {
                return EXIT_SUCCESS;
            }
            if (choice == "1") {
                VehicleRequest input;
                input.cardId = readLine("Card ID: ");
                input.plate = readLine("License plate: ");
                input.role = readLine("Role (1=student, 2=lecturer): ") == "2"
                                 ? UserRole::Lecturer
                                 : UserRole::Student;
                input.vehicleType = readLine("Vehicle (1=motorcycle, 2=car): ") == "2"
                                        ? VehicleType::Car
                                        : VehicleType::Motorcycle;
                input.gateId = readLine("Gate [GATE_A]: ");
                if (parking::trim(input.gateId).empty()) {
                    input.gateId = "GATE_A";
                }
                input.requestedAt = readTime("Entry time YYYY-MM-DD HH:MM");
                printCheckIn(input, system.checkIn(input));
            } else if (choice == "2") {
                const std::string card = readLine("Card ID: ");
                const auto result = system.checkOut(
                    card, readTime("Exit time YYYY-MM-DD HH:MM"));
                std::cout << result.message;
                if (result.success) {
                    std::cout << ", fee=" << moneyText(result.fee);
                }
                std::cout << '\n';
                for (const auto& admission : result.automaticAdmissions) {
                    std::cout << "  Automatically assigned " << admission.slotId << " to "
                              << admission.cardId
                              << (admission.fromHolding ? " (from holding)" : " (from queue)")
                              << '\n';
                    printRoute(admission.route);
                }
            } else if (choice == "3") {
                const auto matches = system.fuzzySearch(readLine("License-plate query: "), 3);
                for (const auto& match : matches) {
                    std::cout << match.plate << " | distance=" << match.editDistance
                              << " | card=" << match.cardId << " | slot=" << match.slotId
                              << '\n';
                }
            } else if (choice == "4") {
                const auto readings = parking::DataLoader::loadCameraReadings(
                    joinPath(dataDirectory, "camera_logs.csv"));
                for (const auto& reading : readings) {
                    std::cout << parking::formatDateTime(reading.observedAt) << " | "
                              << reading.cameraId << " | " << reading.recognizedPlate << '\n';
                    for (const auto& match : system.fuzzySearch(reading.recognizedPlate, 3)) {
                        std::cout << "    -> " << match.plate
                                  << " (d=" << match.editDistance << ")\n";
                    }
                }
            } else if (choice == "5") {
                showStatus(system);
            } else if (choice == "6") {
                if (!system.pendingRelocation().has_value()) {
                    std::cout << "No relocation plan is pending.\n";
                } else {
                    const auto result =
                        system.confirmRelocation(
                            system.pendingRelocation()->planId,
                            readTime("Confirmation time YYYY-MM-DD HH:MM"));
                    std::cout << result.message << '\n';
                    if (!result.temporaryRemovalOrder.empty() ||
                        !result.restoreOrder.empty()) {
                        std::cout << "  Current plan - remove: ";
                        for (const auto& blocker : result.temporaryRemovalOrder) {
                            std::cout << blocker.slotId << ' ';
                        }
                        std::cout << "\n  Restore: ";
                        for (const auto& blocker : result.restoreOrder) {
                            std::cout << blocker.slotId << ' ';
                        }
                        std::cout << '\n';
                    }
                    if (result.success) {
                        printRoute(result.lecturerRoute);
                    }
                }
            } else if (choice == "7") {
                const std::string gate = readLine("Gate [GATE_A]: ");
                const std::string actualGate = parking::trim(gate).empty() ? "GATE_A" : gate;
                const Zone zone = readLine("Zone (1=student, 2=lecturer): ") == "2"
                                      ? Zone::Lecturer
                                      : Zone::Student;
                const VehicleType type = readLine("Vehicle (1=motorcycle, 2=car): ") == "2"
                                             ? VehicleType::Car
                                             : VehicleType::Motorcycle;
                printRoute(system.graph().bfsToNearestSlot(actualGate, zone, type));
                printRoute(system.graph().shortestPathToNearestSlot(actualGate, zone, type));
            } else if (choice == "8") {
                for (const auto& event : system.historySortedByTime()) {
                    std::cout << event.id << " | " << parking::formatDateTime(event.time)
                              << " | " << event.event << " | " << event.cardId << " | "
                              << event.fromSlot << " -> " << event.toSlot
                              << " | " << moneyText(event.fee) << '\n';
                }
            } else if (choice == "9") {
                const auto errors = system.validateInvariants();
                if (errors.empty()) {
                    std::cout << "PASS - all invariants hold.\n";
                } else {
                    for (const std::string& error : errors) {
                        std::cout << "FAIL: " << error << '\n';
                    }
                }
            } else {
                std::cout << "Invalid selection.\n";
            }
        } catch (const std::exception& error) {
            std::cout << "ERROR: " << error.what() << '\n';
        }
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    std::string dataDirectory = "data";
    bool demo = false;
    std::optional<std::filesystem::path> exportJson;
    std::optional<std::filesystem::path> testEvidence;
    std::optional<std::filesystem::path> sanitizerEvidence;
    for (int index = 1; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--demo") {
            demo = true;
        } else if (argument == "--data-dir" && index + 1 < argc) {
            dataDirectory = argv[++index];
        } else if (argument == "--export-json" && index + 1 < argc) {
            exportJson = std::filesystem::path(argv[++index]);
        } else if (argument == "--test-evidence" && index + 1 < argc) {
            testEvidence = std::filesystem::path(argv[++index]);
        } else if (argument == "--sanitizer-evidence" && index + 1 < argc) {
            sanitizerEvidence = std::filesystem::path(argv[++index]);
        } else if (argument == "--help") {
            std::cout
                << "Usage:\n"
                << "  smart_parking [--demo] [--data-dir PATH]\n"
                << "  smart_parking --export-json PATH [--data-dir PATH]\n"
                << "                [--test-evidence PATH]"
                   " [--sanitizer-evidence PATH]\n";
            return EXIT_SUCCESS;
        } else {
            std::cerr << "Invalid argument: " << argument << '\n';
            return EXIT_FAILURE;
        }
    }

    try {
        if (exportJson.has_value()) {
            const auto result = parking::evidence::exportCanonicalDemo(
                parking::evidence::DemoExportRequest{
                    std::filesystem::path(dataDirectory),
                    *exportJson,
                    testEvidence,
                    sanitizerEvidence});
            std::cout << "Exported " << result.outputFile.string() << " with "
                      << result.eventCount << " C++ events" << '\n';
            std::cout << "Unit test evidence: "
                      << (result.unitTestEvidenceAccepted ? "ACCEPTED" : "NOT_PROVIDED")
                      << '\n';
            std::cout << "Sanitizer evidence: "
                      << (result.sanitizerEvidenceAccepted ? "ACCEPTED" : "NOT_PROVIDED")
                      << '\n';
            if (!result.finalInvariantErrors.empty()) {
                std::cerr << "Final invariant: FAIL\n";
                for (const std::string& error : result.finalInvariantErrors) {
                    std::cerr << "  - " << error << '\n';
                }
                return EXIT_FAILURE;
            }
            std::cout << "Final invariant: PASS\n";
            return EXIT_SUCCESS;
        }
        return demo ? runDemo(dataDirectory) : runInteractive(dataDirectory);
    } catch (const std::exception& error) {
        std::cerr << "STARTUP ERROR: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
