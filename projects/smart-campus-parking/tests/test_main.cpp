#include "domain/Models.hpp"
#include "domain/Types.hpp"
#include "ds/BinaryMinHeap.hpp"
#include "ds/HashTable.hpp"
#include "ds/LinkedQueue.hpp"
#include "ds/LinkedStack.hpp"
#include "ds/MergeSort.hpp"
#include "graph/ParkingGraph.hpp"
#include "io/DataLoader.hpp"
#include "services/FeeCalculator.hpp"
#include "services/FuzzySearch.hpp"
#include "services/ParkingSystem.hpp"

#include <cstdlib>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

#if defined(__SANITIZE_ADDRESS__)
#define PARKING_ADDRESS_SANITIZER_ENABLED 1
#elif defined(__has_feature)
#if __has_feature(address_sanitizer)
#define PARKING_ADDRESS_SANITIZER_ENABLED 1
#endif
#endif

#if !defined(PARKING_ADDRESS_SANITIZER_ENABLED)
#define PARKING_ADDRESS_SANITIZER_ENABLED 0
#endif

constexpr bool sanitizerTargetAttested() {
#if defined(SMART_PARKING_SANITIZER_TARGET) && PARKING_ADDRESS_SANITIZER_ENABLED
    return true;
#else
    return false;
#endif
}

std::string instrumentationIdentity() {
    return sanitizerTargetAttested() ? "ASAN_UBSAN" : "NONE";
}

class TestFailure : public std::runtime_error {
public:
    explicit TestFailure(const std::string& message) : std::runtime_error(message) {}
};

void expect(bool condition, const std::string& message) {
    if (!condition) {
        throw TestFailure(message);
    }
}

template <typename Left, typename Right>
void expectEqual(const Left& left, const Right& right, const std::string& message) {
    if (!(left == right)) {
        throw TestFailure(message);
    }
}

template <typename Function>
void expectThrows(Function function, const std::string& message) {
    try {
        function();
    } catch (const std::exception&) {
        return;
    }
    throw TestFailure(message);
}

class TestRunner {
public:
    void run(const std::string& name, const std::function<void()>& test) {
        try {
            test();
            ++passed_;
            records_.push_back(TestRecord{true, name, {}});
            std::cout << "[PASS] " << name << '\n';
        } catch (const std::exception& error) {
            ++failed_;
            records_.push_back(TestRecord{false, name, error.what()});
            std::cout << "[FAIL] " << name << " -> " << error.what() << '\n';
        }
    }

    int finish(const std::optional<std::filesystem::path>& evidenceFile,
               const std::string& suite) const {
        std::cout << "\nResult: " << passed_ << " PASS, " << failed_ << " FAIL\n";
        if (evidenceFile.has_value()) {
            writeEvidence(*evidenceFile, suite);
            std::cout << "Evidence: " << evidenceFile->string() << '\n';
        }
        return failed_ == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
    }

private:
    struct TestRecord {
        bool passed{false};
        std::string name;
        std::string detail;
    };

    static std::string escapeEvidence(const std::string& value) {
        std::string output;
        for (const char character : value) {
            if (character == '\\') output += "\\\\";
            else if (character == '\n') output += "\\n";
            else if (character == '\r') output += "\\r";
            else if (character == '\t') output += "\\t";
            else output.push_back(character);
        }
        return output;
    }

    static std::string compilerIdentity() {
#if defined(__clang__)
        return std::string("Clang ") + __clang_version__;
#elif defined(__GNUC__)
        return std::string("GCC ") + __VERSION__;
#elif defined(_MSC_VER)
        return std::string("MSVC ") + std::to_string(_MSC_VER);
#else
        return "Unknown C++17 compiler";
#endif
    }

    void writeEvidence(const std::filesystem::path& fileName,
                       const std::string& suite) const {
        if (suite != "UNIT" && suite != "SANITIZER") {
            throw std::invalid_argument("Evidence suite must be UNIT or SANITIZER");
        }
        if (suite == "SANITIZER" && !sanitizerTargetAttested()) {
            throw std::runtime_error(
                "SANITIZER evidence cannot be written by a binary without ASan instrumentation");
        }
        if (fileName.has_parent_path()) {
            std::filesystem::create_directories(fileName.parent_path());
        }
        std::ofstream output(fileName, std::ios::binary | std::ios::trunc);
        if (!output) {
            throw std::runtime_error("Unable to create the test-evidence file");
        }
        const auto now = std::chrono::system_clock::to_time_t(
            std::chrono::system_clock::now());
        output << "SMART_PARKING_TEST_EVIDENCE_V2\n"
               << "producer=smart_parking_tests\n"
               << "suite=" << suite << '\n'
               << "instrumentation=" << instrumentationIdentity() << '\n'
               << "compiler=" << escapeEvidence(compilerIdentity()) << '\n'
               << "generated_at_unix=" << now << '\n'
               << "passed=" << passed_ << '\n'
               << "failed=" << failed_ << '\n';
        for (const TestRecord& record : records_) {
            output << "case=" << (record.passed ? "PASS" : "FAIL") << '\t'
                   << escapeEvidence(record.name) << '\t'
                   << escapeEvidence(record.detail) << '\n';
        }
        output << "END\n";
        output.flush();
        if (!output) {
            throw std::runtime_error("Writing test evidence failed");
        }
    }

    int passed_{0};
    int failed_{0};
    std::vector<TestRecord> records_;
};

std::string locateDataDirectory(const char* executable) {
    const std::filesystem::path executablePath = std::filesystem::absolute(executable);
    const std::vector<std::filesystem::path> candidates = {
        std::filesystem::current_path() / "data",
        std::filesystem::current_path().parent_path() / "data",
        executablePath.parent_path().parent_path() / "data"};
    for (const auto& candidate : candidates) {
        if (std::filesystem::exists(candidate / "nodes.csv")) {
            return candidate.string();
        }
    }
    throw std::runtime_error("Unable to locate the test data directory");
}

std::string pathJoin(const std::string& directory, const std::string& file) {
    return (std::filesystem::path(directory) / file).string();
}

void load(parking::ParkingSystem& system, const std::string& dataDirectory) {
    system.loadMap(pathJoin(dataDirectory, "nodes.csv"),
                   pathJoin(dataDirectory, "edges.csv"));
    system.loadFeePolicy(pathJoin(dataDirectory, "fees.cfg"));
}

parking::VehicleRequest makeRequest(std::string card,
                                    std::string plate,
                                    parking::UserRole role,
                                    parking::VehicleType type,
                                    parking::Timestamp time) {
    return parking::VehicleRequest{std::move(card),
                                   std::move(plate),
                                   role,
                                   type,
                                   "GATE_A",
                                   time,
                                   0};
}

struct MotorcycleScenario {
    parking::Timestamp start{0};
    parking::CheckInResult overflow;
};

MotorcycleScenario prepareRelocationScenario(parking::ParkingSystem& system,
                                             bool addWaitingStudent) {
    const parking::Timestamp start = parking::parseDateTime("2026-07-16 08:00:00");
    const std::vector<parking::VehicleRequest> firstArrivals = {
        makeRequest("GV001", "51F188801", parking::UserRole::Lecturer,
                    parking::VehicleType::Motorcycle, start),
        makeRequest("GV002", "51F188802", parking::UserRole::Lecturer,
                    parking::VehicleType::Motorcycle, start + 60),
        makeRequest("SV001", "59Y222201", parking::UserRole::Student,
                    parking::VehicleType::Motorcycle, start + 120),
        makeRequest("SV002", "60B333302", parking::UserRole::Student,
                    parking::VehicleType::Motorcycle, start + 180),
        makeRequest("SV003", "59X112355", parking::UserRole::Student,
                    parking::VehicleType::Motorcycle, start + 240)};
    for (const auto& arrival : firstArrivals) {
        const auto result = system.checkIn(arrival);
        expectEqual(result.status,
                    parking::CheckInStatus::Parked,
                    "Each setup vehicle must check in successfully");
    }

    const auto overflow = system.checkIn(makeRequest(
        "SVOVER", "59X112345", parking::UserRole::Student,
        parking::VehicleType::Motorcycle, start + 300));
    expectEqual(overflow.status,
                parking::CheckInStatus::Parked,
                "The student vehicle must receive an overflow slot");
    expect(overflow.overflow, "The overflow flag must be set");
    expectEqual(overflow.slotId, std::string("LM03"), "The vehicle must enter LM03");

    const auto secondOverflow = system.checkIn(makeRequest(
        "SVOVER2", "59X112346", parking::UserRole::Student,
        parking::VehicleType::Motorcycle, start + 330));
    expectEqual(secondOverflow.status,
                parking::CheckInStatus::Parked,
                "The second student overflow vehicle must be parked");
    expect(secondOverflow.overflow, "The second vehicle must carry the overflow flag");
    expectEqual(secondOverflow.slotId, std::string("LM04"), "The vehicle must enter LM04");

    if (addWaitingStudent) {
        const auto queued = system.checkIn(makeRequest(
            "SVWAIT", "59X112347", parking::UserRole::Student,
            parking::VehicleType::Motorcycle, start + 360));
        expectEqual(queued.status,
                    parking::CheckInStatus::Queued,
                    "The seventh vehicle must enter the queue");
    }
    return MotorcycleScenario{start, overflow};
}

void expectHealthy(const parking::ParkingSystem& system) {
    const auto errors = system.validateInvariants();
    if (!errors.empty()) {
        throw TestFailure("Invariant failure: " + errors.front());
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 1) {
        return EXIT_FAILURE;
    }
    std::optional<std::filesystem::path> evidenceFile;
    std::string suite = "UNIT";
    for (int index = 1; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--evidence-out" && index + 1 < argc) {
            evidenceFile = std::filesystem::path(argv[++index]);
        } else if (argument == "--suite" && index + 1 < argc) {
            suite = argv[++index];
        } else if (argument == "--help") {
            std::cout << "Usage: smart_parking_tests"
                         " [--evidence-out PATH] [--suite UNIT|SANITIZER]\n";
            return EXIT_SUCCESS;
        } else {
            std::cerr << "Invalid test argument: " << argument << '\n';
            return EXIT_FAILURE;
        }
    }
    if (suite != "UNIT" && suite != "SANITIZER") {
        std::cerr << "Test suite must be UNIT or SANITIZER\n";
        return EXIT_FAILURE;
    }
    if (suite == "SANITIZER" && !sanitizerTargetAttested()) {
        std::cerr << "SANITIZER evidence rejected: this binary was not built"
                     " by a sanitizer target with ASan instrumentation\n";
        return EXIT_FAILURE;
    }
    const std::string dataDirectory = locateDataDirectory(argv[0]);
    TestRunner tests;

    tests.run("HashTable: collision, erase, and rehash", [] {
        struct ConstantHasher {
            std::size_t operator()(int) const noexcept { return 0; }
        };
        parking::ds::HashTable<int, std::string, ConstantHasher> table(2);
        for (int value = 0; value < 100; ++value) {
            expect(table.insert(value, "V" + std::to_string(value)), "Insert failed");
        }
        expect(table.bucketCount() > 2, "HashTable must rehash");
        expectEqual(*table.find(50), std::string("V50"), "Find failed after a collision");
        expect(table.erase(50), "Erasing from the middle of a chain failed");
        expect(table.find(50) == nullptr, "The erased key still exists");
        expectEqual(*table.find(99), std::string("V99"), "Erase broke the chain");
        expect(!table.insert(99, "duplicate"), "A duplicate key was accepted");

        auto moved = std::move(table);
        expect(table.empty(), "The moved-from HashTable is not logically empty");
        expectEqual(*moved.find(99), std::string("V99"), "The HashTable move lost data");
        expect(table.insert(500, "reuse"), "The moved-from HashTable is not reusable");
        expectEqual(*table.find(500), std::string("reuse"), "Find failed on the reused source table");
    });

    tests.run("LinkedQueue: FIFO and empty-to-populated-to-empty lifecycle", [] {
        parking::ds::LinkedQueue<int> queue;
        expect(!queue.dequeue().has_value(), "Dequeue on an empty queue must return nullopt");
        queue.enqueue(1);
        queue.enqueue(2);
        queue.enqueue(3);
        expectEqual(*queue.dequeue(), 1, "FIFO returned the wrong first item");
        expectEqual(*queue.dequeue(), 2, "FIFO returned the wrong second item");
        expectEqual(*queue.dequeue(), 3, "FIFO returned the wrong third item");
        expect(queue.empty(), "The queue must be empty");
        queue.enqueue(4);
        queue.enqueue(5);
        queue.enqueue(6);
        expect(queue.removeFirst([](int value) { return value == 5; }),
               "Unable to remove a middle queue node");
        expectEqual(*queue.dequeue(), 4, "Removal changed the queue front incorrectly");
        expectEqual(*queue.dequeue(), 6, "Removal broke the tail link");
    });

    tests.run("LinkedStack: LIFO", [] {
        parking::ds::LinkedStack<std::string> stack;
        expect(!stack.pop().has_value(), "Pop on an empty stack must return nullopt");
        stack.push("A");
        stack.push("B");
        stack.push("C");
        expectEqual(*stack.pop(), std::string("C"), "LIFO returned the wrong C item");
        expectEqual(*stack.pop(), std::string("B"), "LIFO returned the wrong B item");
        expectEqual(*stack.pop(), std::string("A"), "LIFO returned the wrong A item");
        stack.push("X");
        stack.push("Y");
        auto moved = std::move(stack);
        expect(stack.empty(), "The moved-from stack must be empty");
        expectEqual(*moved.pop(), std::string("Y"), "The stack move lost the top item");
        stack.push("REUSE");
        expectEqual(*stack.pop(), std::string("REUSE"), "The moved-from stack is not reusable");
    });

    tests.run("BinaryMinHeap: priority order", [] {
        parking::ds::BinaryMinHeap<int> heap;
        for (int value : {7, 2, 9, 1, 5, 1}) {
            heap.push(value);
        }
        const std::vector<int> expected = {1, 1, 2, 5, 7, 9};
        for (int value : expected) {
            expectEqual(*heap.pop(), value, "MinHeap pop returned the wrong order");
        }
        expect(!heap.pop().has_value(), "Pop on an empty heap must return nullopt");
    });

    tests.run("MergeSort: stability for equal keys", [] {
        struct Item {
            int key{0};
            int originalOrder{0};
        };
        std::vector<Item> values = {{2, 0}, {1, 1}, {2, 2}, {1, 3}};
        parking::ds::mergeSort(values, [](const Item& left, const Item& right) {
            return left.key < right.key;
        });
        expectEqual(values[0].originalOrder, 1, "MergeSort lost stability at item 1");
        expectEqual(values[1].originalOrder, 3, "MergeSort lost stability at item 2");
        expectEqual(values[2].originalOrder, 0, "MergeSort lost stability at item 3");
        expectEqual(values[3].originalOrder, 2, "MergeSort lost stability at item 4");
    });

    tests.run("String normalization and Levenshtein distance", [] {
        expectEqual(parking::normalizePlate(" 59-X1.123.4s "),
                    std::string("59X11234S"),
                    "License-plate normalization is incorrect");
        expectEqual(parking::FuzzySearch::levenshteinDistance("59X11234S", "59X112345"),
                    1,
                    "A single substitution must have distance 1");
        expectEqual(parking::FuzzySearch::levenshteinDistance("", "ABC"),
                    3,
                    "The empty-string distance is incorrect");
    });

    tests.run("FeeCalculator: 59-, 60-, and 61-minute thresholds", [] {
        const parking::FeeCalculator fees;
        expectEqual(fees.calculate(parking::VehicleType::Motorcycle, 0, 59 * 60),
                    static_cast<parking::Money>(5000),
                    "The fee at 59 minutes is incorrect");
        expectEqual(fees.calculate(parking::VehicleType::Motorcycle, 0, 60 * 60),
                    static_cast<parking::Money>(5000),
                    "The fee at 60 minutes is incorrect");
        expectEqual(fees.calculate(parking::VehicleType::Motorcycle, 0, 61 * 60),
                    static_cast<parking::Money>(10000),
                    "The fee at 61 minutes is incorrect");
        expectThrows([&] { (void)fees.calculate(parking::VehicleType::Car, 10, 9); },
                     "A negative parking duration must be rejected");
    });

    tests.run("DataLoader: quoted CSV fields and camera logs", [&] {
        const auto fields = parking::DataLoader::parseCsvLine("A,\"B,C\",\"D\"\"E\"");
        expectEqual(fields.size(), static_cast<std::size_t>(3), "The CSV column count is incorrect");
        expectEqual(fields[1], std::string("B,C"), "A comma-containing field was parsed incorrectly");
        expectEqual(fields[2], std::string("D\"E"), "An escaped quotation mark was parsed incorrectly");
        const auto logs = parking::DataLoader::loadCameraReadings(
            pathJoin(dataDirectory, "camera_logs.csv"));
        expectEqual(logs.size(), static_cast<std::size_t>(4), "The camera-log count is incorrect");
    });

    tests.run("Graph: Dijkstra minimizes distance; BFS minimizes edge count", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const auto bfs = system.graph().bfsToNearestSlot(
            "GATE_A", parking::Zone::Lecturer, parking::VehicleType::Motorcycle);
        const auto dijkstra = system.graph().shortestPathToNearestSlot(
            "GATE_A", parking::Zone::Lecturer, parking::VehicleType::Motorcycle);
        expect(bfs.found && dijkstra.found, "Both algorithms must find a route");
        expectEqual(bfs.totalDistance, static_cast<std::int64_t>(20), "The BFS demo distance is incorrect");
        expectEqual(dijkstra.totalDistance, static_cast<std::int64_t>(10), "The Dijkstra distance is incorrect");
        expectEqual(dijkstra.destinationSlotId, std::string("LM01"), "The nearest slot is incorrect");
    });

    tests.run("Graph: deterministic slot-ID tie-break", [] {
        parking::ParkingGraph graph;
        parking::ParkingNode gate;
        gate.id = "G";
        gate.label = "Gate";
        gate.type = parking::NodeType::Gate;
        graph.addNode(std::move(gate));

        parking::ParkingNode slotB;
        slotB.id = "SLOT_B";
        slotB.label = "B";
        slotB.type = parking::NodeType::Slot;
        slotB.zone = parking::Zone::Student;
        slotB.acceptedVehicle = parking::VehicleType::Motorcycle;
        graph.addNode(std::move(slotB));

        parking::ParkingNode slotA;
        slotA.id = "SLOT_A";
        slotA.label = "A";
        slotA.type = parking::NodeType::Slot;
        slotA.zone = parking::Zone::Student;
        slotA.acceptedVehicle = parking::VehicleType::Motorcycle;
        graph.addNode(std::move(slotA));

        parking::ParkingNode slotMax;
        slotMax.id = "SLOT_MAX";
        slotMax.label = "Max";
        slotMax.type = parking::NodeType::Slot;
        slotMax.zone = parking::Zone::Student;
        slotMax.acceptedVehicle = parking::VehicleType::Motorcycle;
        graph.addNode(std::move(slotMax));
        graph.addEdge("G", "SLOT_B", 5);
        graph.addEdge("G", "SLOT_A", 5);
        graph.addEdge("G", "SLOT_MAX", std::numeric_limits<std::int64_t>::max());
        const auto route = graph.shortestPathToNearestSlot(
            "G", parking::Zone::Student, parking::VehicleType::Motorcycle);
        expectEqual(route.destinationSlotId, std::string("SLOT_A"), "The slot-ID tie-break is incorrect");
        const auto maxRoute = graph.shortestPathToNode("G", "SLOT_MAX");
        expect(maxRoute.found, "An INT64_MAX edge was treated as unreachable");
        expectEqual(maxRoute.totalDistance,
                    std::numeric_limits<std::int64_t>::max(),
                    "The INT64_MAX distance is incorrect");
        expectThrows([&] { graph.addEdge("G", "SLOT_A", -1); },
                     "A negative edge must be rejected");

        // The parent-ID tie-break must update the path without pushing another
        // heap entry at the same distance.
        parking::ParkingGraph parentTieGraph;
        const auto addGraphNode = [&parentTieGraph](const std::string& id,
                                                    parking::NodeType type) {
            parking::ParkingNode node;
            node.id = id;
            node.label = id;
            node.type = type;
            parentTieGraph.addNode(std::move(node));
        };
        addGraphNode("G2", parking::NodeType::Gate);
        addGraphNode("Z", parking::NodeType::Junction);
        addGraphNode("A", parking::NodeType::Junction);
        addGraphNode("T", parking::NodeType::Junction);
        parentTieGraph.addEdge("G2", "Z", 1);
        parentTieGraph.addEdge("Z", "T", 4);
        parentTieGraph.addEdge("G2", "A", 4);
        parentTieGraph.addEdge("A", "T", 1);

        const auto parentTieRoute = parentTieGraph.shortestPathToNode("G2", "T");
        expect(parentTieRoute.found, "The parent-tie route was not found");
        expectEqual(parentTieRoute.totalDistance,
                    static_cast<std::int64_t>(5),
                    "The parent-tie distance is incorrect");
        expectEqual(parentTieRoute.path,
                    std::vector<std::string>({"G2", "A", "T"}),
                    "The parent-ID tie-break did not select the smaller ID");
    });

    tests.run("DataLoader: invalid edge file preserves the previous graph", [&] {
        parking::ParkingGraph graph;
        parking::DataLoader::loadParkingMap(graph,
                                            pathJoin(dataDirectory, "nodes.csv"),
                                            pathJoin(dataDirectory, "edges.csv"));
        const std::size_t oldNodes = graph.nodeCount();
        expectThrows(
            [&] {
                parking::DataLoader::loadParkingMap(
                    graph,
                    pathJoin(dataDirectory, "nodes.csv"),
                    pathJoin(dataDirectory, "test_invalid_edges.csv"));
            },
            "A file containing a negative edge must be rejected");
        expectEqual(graph.nodeCount(), oldNodes, "A failed load changed the previous graph");
    });

    tests.run("Check-in/check-out and duplicate rejection", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const parking::Timestamp start = parking::parseDateTime("2026-07-16 08:00:00");
        const auto first = system.checkIn(makeRequest(
            "CARD01", "59X123456", parking::UserRole::Student,
            parking::VehicleType::Motorcycle, start));
        expectEqual(first.status, parking::CheckInStatus::Parked, "Check-in failed");
        const auto duplicateCard = system.checkIn(makeRequest(
            "CARD01", "59X123457", parking::UserRole::Student,
            parking::VehicleType::Motorcycle, start + 1));
        expectEqual(duplicateCard.status,
                    parking::CheckInStatus::Rejected,
                    "A duplicate card was not rejected");
        const auto duplicatePlate = system.checkIn(makeRequest(
            "CARD02", "59-X1.234.56", parking::UserRole::Student,
            parking::VehicleType::Motorcycle, start + 2));
        expectEqual(duplicatePlate.status,
                    parking::CheckInStatus::Rejected,
                    "A duplicate license plate was not rejected");
        const auto out = system.checkOut("CARD01", start + 61 * 60);
        expect(out.success, "Check-out failed");
        expectEqual(out.fee, static_cast<parking::Money>(10000), "The check-out fee is incorrect");
        expectHealthy(system);
    });

    tests.run("Queue: three waiting vehicles are admitted in FIFO order", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const parking::Timestamp start = parking::parseDateTime("2026-07-16 08:00:00");
        for (int index = 1; index <= 3; ++index) {
            system.checkIn(makeRequest("GV" + std::to_string(index),
                                       "51F80000" + std::to_string(index),
                                       parking::UserRole::Lecturer,
                                       parking::VehicleType::Motorcycle,
                                       start + index));
            system.checkIn(makeRequest("SV" + std::to_string(index),
                                       "59X70000" + std::to_string(index),
                                       parking::UserRole::Student,
                                       parking::VehicleType::Motorcycle,
                                       start + 10 + index));
        }
        const auto fourthLecturer = system.checkIn(makeRequest(
            "GV4", "51F800004", parking::UserRole::Lecturer,
            parking::VehicleType::Motorcycle, start + 4));
        expectEqual(fourthLecturer.status,
                    parking::CheckInStatus::Parked,
                    "LM04 was not filled during setup");

        for (int index = 1; index <= 3; ++index) {
            const auto queued = system.checkIn(makeRequest(
                "WAIT" + std::to_string(index),
                "59X79999" + std::to_string(index),
                parking::UserRole::Student,
                parking::VehicleType::Motorcycle,
                start + 20 + index));
            expectEqual(queued.status,
                        parking::CheckInStatus::Queued,
                        "The vehicle must enter the Queue");
            expectEqual(queued.queuePosition,
                        static_cast<std::size_t>(index),
                        "The Queue position is incorrect");
        }
        for (int index = 1; index <= 3; ++index) {
            const auto out = system.checkOut("SV" + std::to_string(index),
                                             start + 3600 + index);
            expect(out.success, "The check-out that should free a slot failed");
            expectEqual(out.automaticAdmissions.size(),
                        static_cast<std::size_t>(1),
                        "A waiting vehicle was not admitted automatically");
            expectEqual(out.automaticAdmissions[0].cardId,
                        "WAIT" + std::to_string(index),
                        "The Queue did not preserve FIFO order");
        }
        expectHealthy(system);
    });

    tests.run("Relocation: Heap selects earliest vehicle; Stack preserves order", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const MotorcycleScenario scenario = prepareRelocationScenario(system, false);
        const auto lecturer = system.checkIn(makeRequest(
            "GV003", "51F188803", parking::UserRole::Lecturer,
            parking::VehicleType::Motorcycle, scenario.start + 420));
        expectEqual(lecturer.status,
                    parking::CheckInStatus::RelocationRequired,
                    "Relocation must be required");
        expect(lecturer.relocation.has_value(), "The relocation plan is missing");
        const auto& plan = *lecturer.relocation;
        expectEqual(plan.targetStudentCardId, std::string("SVOVER"), "The Heap selected the wrong vehicle");
        expectEqual(plan.temporaryRemovalOrder.size(),
                    static_cast<std::size_t>(2),
                    "The blocking vehicles are missing");
        expectEqual(plan.temporaryRemovalOrder[0].slotId,
                    std::string("LM01"),
                    "The PUSH order is incorrect");
        expectEqual(plan.temporaryRemovalOrder[1].slotId,
                    std::string("LM02"),
                    "The PUSH order is incorrect");
        expectEqual(plan.restoreOrder[0].slotId,
                    std::string("LM02"),
                    "The POP order is incorrect");
        expectEqual(plan.restoreOrder[1].slotId,
                    std::string("LM01"),
                    "The POP order is incorrect");

        const parking::Timestamp confirmedAt = scenario.start + 2 * 60 * 60;
        const auto confirmed = system.confirmRelocation(plan.planId, confirmedAt);
        expect(confirmed.success, "Relocation confirmation failed");
        const auto movedStudent = system.findSession("SVOVER");
        expect(movedStudent.has_value(), "The student session was lost");
        expectEqual(movedStudent->status,
                    parking::SessionStatus::Holding,
                    "The student vehicle must enter Holding");
        const auto lecturerSession = system.findSession("GV003");
        expect(lecturerSession.has_value(), "The lecturer session was not created");
        expectEqual(lecturerSession->slotId, std::string("LM03"), "The lecturer received the wrong slot");
        expectEqual(system.findSession("GV001")->slotId,
                    std::string("LM01"),
                    "The LM01 blocking vehicle was not restored");
        expectEqual(system.findSession("GV002")->slotId,
                    std::string("LM02"),
                    "The LM02 blocking vehicle was not restored");
        const auto lecturerOut = system.checkOut("GV003", confirmedAt + 60);
        expectEqual(lecturerOut.fee,
                    static_cast<parking::Money>(5000),
                    "The lecturer must not be charged for time spent awaiting confirmation");
        expectHealthy(system);

        // With two disconnected components, the Heap must skip an earlier
        // candidate unreachable from the lecturer's gate and select the earliest
        // vehicle in the reachable component.
        parking::ParkingSystem components;
        components.loadMap(pathJoin(dataDirectory, "test_component_nodes.csv"),
                           pathJoin(dataDirectory, "test_component_edges.csv"));
        components.loadFeePolicy(pathJoin(dataDirectory, "fees.cfg"));
        const parking::Timestamp base =
            parking::parseDateTime("2026-07-17 08:00:00");
        const auto atGate = [&](std::string card,
                                std::string plate,
                                parking::UserRole role,
                                parking::Timestamp time,
                                std::string gate) {
            auto input = makeRequest(std::move(card),
                                     std::move(plate),
                                     role,
                                     parking::VehicleType::Motorcycle,
                                     time);
            input.gateId = std::move(gate);
            return input;
        };
        expectEqual(components.checkIn(atGate("AFILL", "59A111111",
                                               parking::UserRole::Student,
                                               base, "GATE_A")).status,
                    parking::CheckInStatus::Parked,
                    "The student zone in component A was not filled");
        expect(components.checkIn(atGate("OVER_A", "59A111112",
                                         parking::UserRole::Student,
                                         base + 10, "GATE_A")).overflow,
               "No overflow vehicle was created in component A");
        expectEqual(components.checkIn(atGate("BFILL", "59B111111",
                                               parking::UserRole::Student,
                                               base + 20, "GATE_B")).status,
                    parking::CheckInStatus::Parked,
                    "The student zone in component B was not filled");
        expect(components.checkIn(atGate("OVER_B", "59B111112",
                                         parking::UserRole::Student,
                                         base + 30, "GATE_B")).overflow,
               "No overflow vehicle was created in component B");

        const auto lecturerB = components.checkIn(atGate(
            "GV_B", "51B111111", parking::UserRole::Lecturer, base + 40, "GATE_B"));
        expect(lecturerB.relocation.has_value(), "The lecturer in component B did not create a plan");
        expectEqual(lecturerB.relocation->targetStudentCardId,
                    std::string("OVER_B"),
                    "The Heap selected an earlier vehicle that is unreachable in component A");
        expect(components.confirmRelocation(lecturerB.relocation->planId,
                                            base + 50).success,
               "The reachable plan in component B could not be confirmed");
        const auto lecturerA = components.checkIn(atGate(
            "GV_A", "51A111111", parking::UserRole::Lecturer, base + 60, "GATE_A"));
        expect(lecturerA.relocation.has_value(),
               "The temporarily popped unreachable candidate was not reinserted into the Heap");
        expectEqual(lecturerA.relocation->targetStudentCardId,
                    std::string("OVER_A"),
                    "The Heap lost the component A candidate after selecting component B");
        expectHealthy(components);
    });

    tests.run("Relocation: target check-out before confirmation preserves lecturer request", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const MotorcycleScenario scenario = prepareRelocationScenario(system, false);
        const auto lecturer = system.checkIn(makeRequest(
            "GV003", "51F188803", parking::UserRole::Lecturer,
            parking::VehicleType::Motorcycle, scenario.start + 420));
        expect(lecturer.relocation.has_value(), "A plan must exist before check-out");
        const std::string oldPlan = lecturer.relocation->planId;

        const auto targetOut = system.checkOut("SVOVER", scenario.start + 430);
        expect(targetOut.success, "Target check-out failed");
        expect(!system.pendingRelocation().has_value(), "The previous plan was not canceled");
        expectEqual(targetOut.automaticAdmissions.size(),
                    static_cast<std::size_t>(1),
                    "The waiting lecturer did not receive the newly freed slot");
        expectEqual(targetOut.automaticAdmissions[0].cardId,
                    std::string("GV003"),
                    "The wrong vehicle received the slot after plan cancellation");
        expect(system.findSession("GV003").has_value(), "The lecturer request was lost");
        expect(!system.confirmRelocation(oldPlan, scenario.start + 431).success,
               "The canceled plan could still be confirmed");
        expectHealthy(system);
    });

    tests.run("Pending relocation has priority and plan cancellation preserves Heap candidate", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const MotorcycleScenario scenario = prepareRelocationScenario(system, true);

        const auto firstLecturer = system.checkIn(makeRequest(
            "GV003", "51F188803", parking::UserRole::Lecturer,
            parking::VehicleType::Motorcycle, scenario.start + 420));
        expectEqual(firstLecturer.status,
                    parking::CheckInStatus::RelocationRequired,
                    "The first lecturer must create a pending plan");
        const auto laterLecturer = system.checkIn(makeRequest(
            "GV004", "51F188804", parking::UserRole::Lecturer,
            parking::VehicleType::Motorcycle, scenario.start + 421));
        expectEqual(laterLecturer.status,
                    parking::CheckInStatus::Queued,
                    "The later lecturer must enter the Queue");

        const auto firstFree = system.checkOut("GV001", scenario.start + 430);
        expectEqual(firstFree.automaticAdmissions.size(),
                    static_cast<std::size_t>(1),
                    "The pending lecturer did not receive the newly freed slot");
        expectEqual(firstFree.automaticAdmissions[0].cardId,
                    std::string("GV003"),
                    "A later lecturer or student bypassed the pending lecturer");
        expect(!system.pendingRelocation().has_value(), "The plan was not canceled after direct allocation");
        expectEqual(system.waitingCount(),
                    static_cast<std::size_t>(2),
                    "The lecturer/student Queue changed incorrectly");

        const auto newestLecturer = system.checkIn(makeRequest(
            "GV005", "51F188805", parking::UserRole::Lecturer,
            parking::VehicleType::Motorcycle, scenario.start + 435));
        expectEqual(newestLecturer.status,
                    parking::CheckInStatus::Queued,
                    "A new lecturer incorrectly created a plan ahead of the existing lecturer Queue");
        expectEqual(newestLecturer.queuePosition,
                    static_cast<std::size_t>(2),
                    "The FIFO position in the lecturer Queue is incorrect");

        const auto secondFree = system.checkOut("GV003", scenario.start + 440);
        expectEqual(secondFree.automaticAdmissions[0].cardId,
                    std::string("GV004"),
                    "The later lecturer Queue entry was served out of order");
        expectEqual(system.waitingCount(), static_cast<std::size_t>(2), "A lecturer/student Queue entry was lost");

        const auto thirdFree = system.checkOut("GV004", scenario.start + 445);
        expectEqual(thirdFree.automaticAdmissions[0].cardId,
                    std::string("GV005"),
                    "The lecturer Queue did not preserve FIFO order after two releases");
        expectEqual(system.waitingCount(), static_cast<std::size_t>(1), "The student Queue entry was lost");

        const auto nextLecturer = system.checkIn(makeRequest(
            "GV006", "51F188806", parking::UserRole::Lecturer,
            parking::VehicleType::Motorcycle, scenario.start + 450));
        expect(nextLecturer.relocation.has_value(), "The next relocation plan was not created");
        expectEqual(nextLecturer.relocation->targetStudentCardId,
                    std::string("SVOVER"),
                    "Plan cancellation removed the earliest Heap candidate");
        expectHealthy(system);
    });

    tests.run("Lecturer zone: lecturer Queue has priority over student Queue", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const parking::Timestamp start = parking::parseDateTime("2026-07-16 08:00:00");
        for (int index = 1; index <= 4; ++index) {
            expectEqual(system.checkIn(makeRequest(
                            "GV" + std::to_string(index),
                            "51F70000" + std::to_string(index),
                            parking::UserRole::Lecturer,
                            parking::VehicleType::Motorcycle,
                            start + index)).status,
                        parking::CheckInStatus::Parked,
                        "The lecturer zone was not filled");
        }
        for (int index = 1; index <= 3; ++index) {
            expectEqual(system.checkIn(makeRequest(
                            "SV" + std::to_string(index),
                            "59X60000" + std::to_string(index),
                            parking::UserRole::Student,
                            parking::VehicleType::Motorcycle,
                            start + 10 + index)).status,
                        parking::CheckInStatus::Parked,
                        "The student zone was not filled");
        }
        const auto gvWaiting = system.checkIn(makeRequest(
            "GVWAIT", "51F799991", parking::UserRole::Lecturer,
            parking::VehicleType::Motorcycle, start + 30));
        const auto svWaiting = system.checkIn(makeRequest(
            "SVWAIT", "59X699991", parking::UserRole::Student,
            parking::VehicleType::Motorcycle, start + 31));
        expectEqual(gvWaiting.status, parking::CheckInStatus::Queued, "The lecturer must wait");
        expectEqual(svWaiting.status, parking::CheckInStatus::Queued, "The student must wait");

        const auto out = system.checkOut("GV1", start + 3600);
        expectEqual(out.automaticAdmissions[0].cardId,
                    std::string("GVWAIT"),
                    "The lecturer Queue was not prioritized");
        expectEqual(system.waitingCount(), static_cast<std::size_t>(1), "The student Queue entry was lost");
        expectHealthy(system);
    });

    tests.run("Holding has priority over the waiting Queue", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const MotorcycleScenario scenario = prepareRelocationScenario(system, true);
        const auto lecturer = system.checkIn(makeRequest(
            "GV003", "51F188803", parking::UserRole::Lecturer,
            parking::VehicleType::Motorcycle, scenario.start + 420));
        expect(system.confirmRelocation(lecturer.relocation->planId,
                                        scenario.start + 430).success,
               "Relocation failed");
        expectEqual(system.waitingCount(), static_cast<std::size_t>(1), "The initial Queue count is incorrect");

        const auto firstOut = system.checkOut("SV001", scenario.start + 4000);
        expectEqual(firstOut.automaticAdmissions[0].cardId,
                    std::string("SVOVER"),
                    "Holding was not prioritized");
        expect(firstOut.automaticAdmissions[0].fromHolding, "The admission was not marked as fromHolding");
        expectEqual(system.waitingCount(), static_cast<std::size_t>(1), "A Queue entry was consumed too early");

        const auto secondOut = system.checkOut("SV002", scenario.start + 4100);
        expectEqual(secondOut.automaticAdmissions[0].cardId,
                    std::string("SVWAIT"),
                    "The Queue was not served after Holding");
        expectEqual(system.waitingCount(), static_cast<std::size_t>(0), "The Queue is not empty");
        expectHealthy(system);
    });

    tests.run("Fuzzy Search top-3 active vehicle", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const MotorcycleScenario scenario = prepareRelocationScenario(system, false);
        (void)scenario;
        const auto matches = system.fuzzySearch("59-X1.123.4S", 3);
        expectEqual(matches.size(), static_cast<std::size_t>(3), "The top-three results are missing");
        expectEqual(matches[0].plate, std::string("59X112345"), "The first fuzzy-search result is incorrect");
        expectEqual(matches[0].editDistance, 1, "The first edit distance is incorrect");
        expectEqual(matches[1].plate, std::string("59X112346"), "The second fuzzy-search result is incorrect");
        expectEqual(matches[1].editDistance, 1, "The second edit distance is incorrect");
        expectEqual(matches[2].plate, std::string("59X112355"), "The third fuzzy-search result is incorrect");
        expectEqual(matches[2].editDistance, 2, "The third edit distance is incorrect");
        expectEqual(system.fuzzySearch("59-X1.123.4S", 2).size(),
                    static_cast<std::size_t>(2),
                    "The result limit was not respected");
        expectThrows([&] { system.fuzzySearch("---", 3); },
                     "A query empty after normalization must be rejected");
    });

    tests.run("Car flow: overflow, relocation, rehome, and fee end to end", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const parking::Timestamp start = parking::parseDateTime("2026-07-16 08:00:00");
        expectEqual(system.checkIn(makeRequest(
                        "GVC1", "51A900001", parking::UserRole::Lecturer,
                        parking::VehicleType::Car, start)).status,
                    parking::CheckInStatus::Parked,
                    "The lecturer car did not enter LC01");
        expectEqual(system.checkIn(makeRequest(
                        "SVC1", "59A800001", parking::UserRole::Student,
                        parking::VehicleType::Car, start + 60)).status,
                    parking::CheckInStatus::Parked,
                    "The first student car did not enter SC01");
        expectEqual(system.checkIn(makeRequest(
                        "SVC2", "59A800002", parking::UserRole::Student,
                        parking::VehicleType::Car, start + 120)).status,
                    parking::CheckInStatus::Parked,
                    "The second student car did not enter SC02");
        const auto overflowCar = system.checkIn(makeRequest(
            "SVCOVER", "59A800003", parking::UserRole::Student,
            parking::VehicleType::Car, start + 180));
        expect(overflowCar.overflow && overflowCar.slotId == "LC02",
               "The student car did not use LC02 as overflow");

        const auto lecturerCar = system.checkIn(makeRequest(
            "GVC2", "51A900002", parking::UserRole::Lecturer,
            parking::VehicleType::Car, start + 240));
        expect(lecturerCar.relocation.has_value(), "The lecturer car did not create a relocation plan");
        expectEqual(lecturerCar.relocation->targetStudentCardId,
                    std::string("SVCOVER"),
                    "The car Heap selected the wrong target");
        expectEqual(lecturerCar.relocation->temporaryRemovalOrder[0].slotId,
                    std::string("LC01"),
                    "The car Stack is missing the LC01 blocker");
        expect(system.confirmRelocation(lecturerCar.relocation->planId,
                                        start + 300).success,
               "Car relocation confirmation failed");

        const auto studentOut = system.checkOut("SVC1", start + 3000);
        expectEqual(studentOut.automaticAdmissions[0].cardId,
                    std::string("SVCOVER"),
                    "The car in Holding was not rehomed");
        const auto lecturerOut = system.checkOut("GVC2", start + 300 + 61 * 60);
        expectEqual(lecturerOut.fee,
                    static_cast<parking::Money>(30000),
                    "The 61-minute car fee must be 30,000 VND");
        expectHealthy(system);
    });

    tests.run("Vehicle-type Queues prevent head-of-line blocking", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const parking::Timestamp start = parking::parseDateTime("2026-07-16 08:00:00");
        for (int index = 1; index <= 2; ++index) {
            system.checkIn(makeRequest("GVC" + std::to_string(index),
                                       "51A90000" + std::to_string(index),
                                       parking::UserRole::Lecturer,
                                       parking::VehicleType::Car,
                                       start + index));
            system.checkIn(makeRequest("SVC" + std::to_string(index),
                                       "59A80000" + std::to_string(index),
                                       parking::UserRole::Student,
                                       parking::VehicleType::Car,
                                       start + 10 + index));
        }
        const auto carWaiting = system.checkIn(makeRequest(
            "CARWAIT", "59A899999", parking::UserRole::Student,
            parking::VehicleType::Car, start + 20));
        expectEqual(carWaiting.status, parking::CheckInStatus::Queued, "The car must wait");
        const auto motorcycle = system.checkIn(makeRequest(
            "MOTO", "59X123499", parking::UserRole::Student,
            parking::VehicleType::Motorcycle, start + 21));
        expectEqual(motorcycle.status,
                    parking::CheckInStatus::Parked,
                    "The car Queue blocked a motorcycle");
        expectHealthy(system);
    });

    tests.run("History uses MergeSort and preserves invariants after operations", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const parking::Timestamp start = parking::parseDateTime("2026-07-16 08:00:00");
        system.checkIn(makeRequest("A", "59X111111", parking::UserRole::Student,
                                   parking::VehicleType::Motorcycle, start + 20));
        system.checkIn(makeRequest("B", "59X111112", parking::UserRole::Student,
                                   parking::VehicleType::Motorcycle, start + 10));
        system.checkOut("A", start + 3700);
        const auto history = system.historySortedByTime();
        for (std::size_t index = 1; index < history.size(); ++index) {
            expect(history[index - 1].time <= history[index].time,
                   "History is not sorted by time");
        }
        const auto byFee = system.historySortedByFeeDescending();
        for (std::size_t index = 1; index < byFee.size(); ++index) {
            expect(byFee[index - 1].fee >= byFee[index].fee,
                   "History is not sorted by descending fee");
        }
        expectHealthy(system);
    });

    tests.run("Input validation and unreachable graph paths", [&] {
        parking::ParkingSystem system;
        load(system, dataDirectory);
        const parking::Timestamp start = parking::parseDateTime("2026-07-16 08:00:00");
        const auto invalidPlate = system.checkIn(makeRequest(
            "CARD", "---", parking::UserRole::Student,
            parking::VehicleType::Motorcycle, start));
        expectEqual(invalidPlate.status,
                    parking::CheckInStatus::Rejected,
                    "An empty license plate was not rejected");
        auto badGate = makeRequest("CARD2", "59X123456", parking::UserRole::Student,
                                   parking::VehicleType::Motorcycle, start);
        badGate.gateId = "NO_GATE";
        expectEqual(system.checkIn(badGate).status,
                    parking::CheckInStatus::Rejected,
                    "An invalid gate was not rejected");
        expect(!system.graph().shortestPathToNode("NO_GATE", "SM01").found,
               "The graph found a route from an invalid gate");
        expectThrows([] { (void)parking::parseDateTime("2026-02-31 08:00"); },
                     "The invalid date February 31 was accepted");
        expectThrows([] { (void)parking::parseDateTime("2026-13-01 08:00"); },
                     "Month 13 was accepted");
        expectThrows([] { (void)parking::parseDateTime("2026-07-16 08:00 abc"); },
                     "Trailing characters after the timestamp were accepted");
    });

    tests.run("HashTable stress: 10,000 keys", [] {
        parking::ds::HashTable<std::string, int, parking::ds::StringHasher> table(5);
        for (int index = 0; index < 10000; ++index) {
            table.insert("CARD-" + std::to_string(index), index);
        }
        expectEqual(table.size(), static_cast<std::size_t>(10000), "Keys were lost during the stress test");
        for (int index = 0; index < 10000; index += 137) {
            const int* value = table.find("CARD-" + std::to_string(index));
            expect(value != nullptr && *value == index, "Stress-test lookup returned an incorrect value");
        }
    });

    return tests.finish(evidenceFile, suite);
}
