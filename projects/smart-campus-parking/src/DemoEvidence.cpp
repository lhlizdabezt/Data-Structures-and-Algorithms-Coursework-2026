#include "evidence/DemoEvidence.hpp"

#include "domain/Models.hpp"
#include "domain/Types.hpp"
#include "ds/LinkedStack.hpp"
#include "io/DataLoader.hpp"
#include "services/ParkingSystem.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace parking::evidence {
namespace {

struct Json {
    enum class Kind { Null, Boolean, Integer, Number, String, Array, Object };

    Kind kind{Kind::Null};
    bool boolean{false};
    std::int64_t integer{0};
    double number{0.0};
    std::string text;
    std::vector<Json> items;
    std::vector<std::string> keys;

    static Json null() { return Json{}; }

    static Json booleanValue(bool value) {
        Json result;
        result.kind = Kind::Boolean;
        result.boolean = value;
        return result;
    }

    static Json integerValue(std::int64_t value) {
        Json result;
        result.kind = Kind::Integer;
        result.integer = value;
        return result;
    }

    static Json numberValue(double value) {
        if (!std::isfinite(value)) {
            throw std::runtime_error("A non-finite number cannot be exported to JSON");
        }
        Json result;
        result.kind = Kind::Number;
        result.number = value;
        return result;
    }

    static Json stringValue(std::string value) {
        Json result;
        result.kind = Kind::String;
        result.text = std::move(value);
        return result;
    }

    static Json array() {
        Json result;
        result.kind = Kind::Array;
        return result;
    }

    static Json object() {
        Json result;
        result.kind = Kind::Object;
        return result;
    }

    void push(Json value) {
        if (kind != Kind::Array) {
            throw std::logic_error("Json::push requires an Array");
        }
        items.push_back(std::move(value));
    }

    void add(std::string key, Json value) {
        if (kind != Kind::Object) {
            throw std::logic_error("Json::add requires an Object");
        }
        keys.push_back(std::move(key));
        items.push_back(std::move(value));
    }
};

Json text(std::string value) { return Json::stringValue(std::move(value)); }
Json integer(std::int64_t value) { return Json::integerValue(value); }
Json boolean(bool value) { return Json::booleanValue(value); }

Json stringArray(const std::vector<std::string>& values) {
    Json output = Json::array();
    for (const std::string& value : values) {
        output.push(text(value));
    }
    return output;
}

void writeEscapedString(std::ostream& output, const std::string& value) {
    output.put('"');
    for (const char rawCharacter : value) {
        const unsigned char character = static_cast<unsigned char>(rawCharacter);
        switch (character) {
            case '"': output << "\\\""; break;
            case '\\': output << "\\\\"; break;
            case '\b': output << "\\b"; break;
            case '\f': output << "\\f"; break;
            case '\n': output << "\\n"; break;
            case '\r': output << "\\r"; break;
            case '\t': output << "\\t"; break;
            default:
                if (character < 0x20U) {
                    const auto flags = output.flags();
                    const char fill = output.fill();
                    output << "\\u" << std::hex << std::uppercase << std::setw(4)
                           << std::setfill('0') << static_cast<unsigned int>(character);
                    output.flags(flags);
                    output.fill(fill);
                } else {
                    output.put(static_cast<char>(character));
                }
        }
    }
    output.put('"');
}

void writeJson(std::ostream& output, const Json& value, int depth = 0) {
    const auto indent = [&](int level) {
        for (int index = 0; index < level * 2; ++index) {
            output.put(' ');
        }
    };

    switch (value.kind) {
        case Json::Kind::Null:
            output << "null";
            break;
        case Json::Kind::Boolean:
            output << (value.boolean ? "true" : "false");
            break;
        case Json::Kind::Integer:
            output << value.integer;
            break;
        case Json::Kind::Number: {
            std::ostringstream number;
            number.imbue(std::locale::classic());
            number << std::setprecision(12) << value.number;
            output << number.str();
            break;
        }
        case Json::Kind::String:
            writeEscapedString(output, value.text);
            break;
        case Json::Kind::Array:
            output << '[';
            if (!value.items.empty()) {
                output << '\n';
                for (std::size_t index = 0; index < value.items.size(); ++index) {
                    indent(depth + 1);
                    writeJson(output, value.items[index], depth + 1);
                    output << (index + 1 == value.items.size() ? "\n" : ",\n");
                }
                indent(depth);
            }
            output << ']';
            break;
        case Json::Kind::Object:
            output << '{';
            if (!value.items.empty()) {
                output << '\n';
                for (std::size_t index = 0; index < value.items.size(); ++index) {
                    indent(depth + 1);
                    writeEscapedString(output, value.keys[index]);
                    output << ": ";
                    writeJson(output, value.items[index], depth + 1);
                    output << (index + 1 == value.items.size() ? "\n" : ",\n");
                }
                indent(depth);
            }
            output << '}';
            break;
    }
}

std::string joinPath(const std::filesystem::path& directory, const std::string& file) {
    return (directory / file).string();
}

std::string formatUtc(std::time_t value) {
    std::tm result{};
#if defined(_WIN32)
    if (gmtime_s(&result, &value) != 0) {
        throw std::runtime_error("Unable to format UTC time");
    }
#else
    if (gmtime_r(&value, &result) == nullptr) {
        throw std::runtime_error("Unable to format UTC time");
    }
#endif
    std::ostringstream output;
    output << std::put_time(&result, "%Y-%m-%dT%H:%M:%SZ");
    return output.str();
}

std::string formatVietnamTime(Timestamp value) {
    constexpr Timestamp vietnamUtcOffsetSeconds = 7 * 60 * 60;
    const std::time_t shifted = static_cast<std::time_t>(value + vietnamUtcOffsetSeconds);
    std::tm result{};
#if defined(_WIN32)
    if (gmtime_s(&result, &shifted) != 0) {
        throw std::runtime_error("Unable to format Vietnam time");
    }
#else
    if (gmtime_r(&shifted, &result) == nullptr) {
        throw std::runtime_error("Unable to format Vietnam time");
    }
#endif
    std::ostringstream output;
    output << std::put_time(&result, "%Y-%m-%d %H:%M:%S");
    return output.str();
}

constexpr std::int64_t daysFromCivil(int year, unsigned month, unsigned day) {
    year -= month <= 2U ? 1 : 0;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const unsigned yearOfEra = static_cast<unsigned>(year - era * 400);
    const unsigned adjustedMonth = month > 2U ? month - 3U : month + 9U;
    const unsigned dayOfYear =
        (153U * adjustedMonth + 2U) / 5U + day - 1U;
    const unsigned dayOfEra =
        yearOfEra * 365U + yearOfEra / 4U - yearOfEra / 100U + dayOfYear;
    return static_cast<std::int64_t>(era) * 146097 +
           static_cast<std::int64_t>(dayOfEra) - 719468;
}

bool isLeapYear(int year) {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

Timestamp parseVietnamTime(const std::string& value) {
    std::tm parsed{};
    std::istringstream input(value);
    input >> std::get_time(&parsed, "%Y-%m-%d %H:%M:%S");
    if (input.fail() || input.peek() != std::char_traits<char>::eof()) {
        throw std::runtime_error("Invalid Vietnam timestamp: " + value);
    }
    const int year = parsed.tm_year + 1900;
    const unsigned month = static_cast<unsigned>(parsed.tm_mon + 1);
    const unsigned day = static_cast<unsigned>(parsed.tm_mday);
    const unsigned hour = static_cast<unsigned>(parsed.tm_hour);
    const unsigned minute = static_cast<unsigned>(parsed.tm_min);
    const unsigned second = static_cast<unsigned>(parsed.tm_sec);
    constexpr unsigned monthLengths[] =
        {31U, 28U, 31U, 30U, 31U, 30U, 31U, 31U, 30U, 31U, 30U, 31U};
    if (month < 1U || month > 12U || hour > 23U || minute > 59U || second > 59U) {
        throw std::runtime_error("Vietnam timestamp is outside the supported range: " + value);
    }
    unsigned maximumDay = monthLengths[month - 1U];
    if (month == 2U && isLeapYear(year)) maximumDay = 29U;
    if (day < 1U || day > maximumDay) {
        throw std::runtime_error("Invalid Vietnam date: " + value);
    }
    constexpr Timestamp secondsPerDay = 24 * 60 * 60;
    constexpr Timestamp vietnamUtcOffsetSeconds = 7 * 60 * 60;
    return daysFromCivil(year, month, day) * secondsPerDay +
           static_cast<Timestamp>(hour * 60U * 60U + minute * 60U + second) -
           vietnamUtcOffsetSeconds;
}

std::string firstCameraTimestampText(const std::filesystem::path& fileName) {
    std::ifstream input(fileName);
    std::string header;
    std::string row;
    if (!input || !std::getline(input, header) || !std::getline(input, row)) {
        throw std::runtime_error("camera_logs.csv does not contain an initial evidence row");
    }
    const std::vector<std::string> columns = DataLoader::parseCsvLine(row);
    if (columns.size() != 3U || columns.front().empty()) {
        throw std::runtime_error("The first camera_logs.csv row is invalid");
    }
    return columns.front();
}

Json timestampJson(Timestamp value) {
    Json output = Json::object();
    output.add("epochSeconds", integer(value));
    output.add("local", text(formatVietnamTime(value)));
    output.add("timezone", text("Asia/Ho_Chi_Minh"));
    return output;
}

Json routeJson(const RouteResult& route) {
    Json output = Json::object();
    output.add("found", boolean(route.found));
    output.add("algorithm", text(route.algorithm));
    output.add("path", stringArray(route.path));
    const std::size_t edgeCount = route.path.empty() ? 0U : route.path.size() - 1U;
    output.add("edgeCount", integer(static_cast<std::int64_t>(edgeCount)));
    output.add("totalWeightMeters", integer(route.totalDistance));
    output.add("destinationSlotId", text(route.destinationSlotId));
    return output;
}

Json requestJson(const VehicleRequest& request) {
    Json output = Json::object();
    output.add("cardId", text(request.cardId));
    output.add("plate", text(request.plate));
    output.add("role", text(toString(request.role)));
    output.add("vehicleType", text(toString(request.vehicleType)));
    output.add("gateId", text(request.gateId));
    output.add("requestedAt", timestampJson(request.requestedAt));
    output.add("sequence", integer(static_cast<std::int64_t>(request.sequence)));
    return output;
}

Json sessionJson(const ParkingSession& session) {
    Json output = Json::object();
    output.add("cardId", text(session.cardId));
    output.add("plate", text(session.plate));
    output.add("role", text(toString(session.role)));
    output.add("vehicleType", text(toString(session.vehicleType)));
    output.add("gateId", text(session.gateId));
    output.add("entryTime", timestampJson(session.entryTime));
    output.add("slotId", text(session.slotId));
    output.add("status", text(toString(session.status)));
    output.add("overflow", boolean(session.overflow));
    output.add("sequence", integer(static_cast<std::int64_t>(session.sequence)));
    return output;
}

Json blockerJson(const BlockerMove& blocker) {
    Json output = Json::object();
    output.add("cardId", text(blocker.cardId));
    output.add("plate", text(blocker.plate));
    output.add("slotId", text(blocker.slotId));
    output.add("depthFromExit", integer(blocker.depthFromExit));
    return output;
}

Json blockersJson(const std::vector<BlockerMove>& blockers) {
    Json output = Json::array();
    for (const BlockerMove& blocker : blockers) {
        output.push(blockerJson(blocker));
    }
    return output;
}

Json relocationPlanJson(const RelocationPlan& plan) {
    Json output = Json::object();
    output.add("planId", text(plan.planId));
    output.add("lecturerRequest", requestJson(plan.lecturerRequest));
    output.add("targetStudentCardId", text(plan.targetStudentCardId));
    output.add("targetStudentPlate", text(plan.targetStudentPlate));
    output.add("targetSlotId", text(plan.targetSlotId));
    output.add("temporaryRemovalOrder", blockersJson(plan.temporaryRemovalOrder));
    output.add("restoreOrder", blockersJson(plan.restoreOrder));
    return output;
}

std::string presentationDecision(const CheckInResult& result) {
    if (result.status == CheckInStatus::Parked && result.overflow) {
        return "OVERFLOW";
    }
    return toString(result.status);
}

Json checkInResultJson(const CheckInResult& result) {
    Json output = Json::object();
    output.add("decision", text(presentationDecision(result)));
    output.add("coreStatus", text(toString(result.status)));
    output.add("message", text(result.message));
    output.add("slotId", text(result.slotId));
    output.add("overflow", boolean(result.overflow));
    output.add("queuePosition", integer(static_cast<std::int64_t>(result.queuePosition)));
    output.add("route", routeJson(result.route));
    output.add("relocation",
               result.relocation.has_value() ? relocationPlanJson(*result.relocation)
                                             : Json::null());
    return output;
}

Json admissionJson(const AdmissionNotice& admission) {
    Json output = Json::object();
    output.add("cardId", text(admission.cardId));
    output.add("plate", text(admission.plate));
    output.add("slotId", text(admission.slotId));
    output.add("fromHolding", boolean(admission.fromHolding));
    output.add("overflow", boolean(admission.overflow));
    output.add("route", routeJson(admission.route));
    return output;
}

Json checkOutResultJson(const CheckOutResult& result) {
    Json admissions = Json::array();
    for (const AdmissionNotice& admission : result.automaticAdmissions) {
        admissions.push(admissionJson(admission));
    }
    Json output = Json::object();
    output.add("success", boolean(result.success));
    output.add("decision", text(result.success ? "CHECKED_OUT" : "REJECTED"));
    output.add("message", text(result.message));
    output.add("feeVnd", integer(result.fee));
    output.add("parkedMinutes", integer(result.parkedMinutes));
    output.add("releasedSlotId", text(result.releasedSlotId));
    output.add("automaticAdmissions", std::move(admissions));
    return output;
}

Json relocationResultJson(const RelocationResult& result) {
    Json output = Json::object();
    output.add("success", boolean(result.success));
    output.add("message", text(result.message));
    output.add("movedStudentCardId", text(result.movedStudentCardId));
    output.add("lecturerCardId", text(result.lecturerCardId));
    output.add("lecturerSlotId", text(result.lecturerSlotId));
    output.add("lecturerRoute", routeJson(result.lecturerRoute));
    output.add("temporaryRemovalOrder", blockersJson(result.temporaryRemovalOrder));
    output.add("restoreOrder", blockersJson(result.restoreOrder));
    return output;
}

Json historyEntryJson(const HistoryEntry& entry) {
    Json output = Json::object();
    output.add("id", integer(static_cast<std::int64_t>(entry.id)));
    output.add("time", timestampJson(entry.time));
    output.add("event", text(entry.event));
    output.add("cardId", text(entry.cardId));
    output.add("plate", text(entry.plate));
    output.add("fromSlot", text(entry.fromSlot));
    output.add("toSlot", text(entry.toSlot));
    output.add("feeVnd", integer(entry.fee));
    return output;
}

Json historyJson(const std::vector<HistoryEntry>& history) {
    Json output = Json::array();
    for (const HistoryEntry& entry : history) {
        output.push(historyEntryJson(entry));
    }
    return output;
}

Json statisticsJson(const ParkingStatistics& stats) {
    Json output = Json::object();
    output.add("totalSlots", integer(static_cast<std::int64_t>(stats.totalSlots)));
    output.add("occupiedSlots", integer(static_cast<std::int64_t>(stats.occupiedSlots)));
    output.add("freeSlots",
               integer(static_cast<std::int64_t>(stats.totalSlots - stats.occupiedSlots)));
    output.add("studentSlots", integer(static_cast<std::int64_t>(stats.studentSlots)));
    output.add("lecturerSlots", integer(static_cast<std::int64_t>(stats.lecturerSlots)));
    output.add("activeSessions", integer(static_cast<std::int64_t>(stats.activeSessions)));
    output.add("holdingVehicles", integer(static_cast<std::int64_t>(stats.holdingVehicles)));
    output.add("waitingVehicles", integer(static_cast<std::int64_t>(stats.waitingVehicles)));
    return output;
}

Json hashIndexJson(const HashIndexStatistics& stats) {
    Json output = Json::object();
    output.add("entryCount", integer(static_cast<std::int64_t>(stats.entryCount)));
    output.add("bucketCount", integer(static_cast<std::int64_t>(stats.bucketCount)));
    output.add("loadFactor", Json::numberValue(stats.loadFactor));
    return output;
}

Json laneJson(const std::string& id,
              UserRole role,
              VehicleType type,
              const std::vector<VehicleRequest>& requests) {
    Json items = Json::array();
    for (const VehicleRequest& request : requests) {
        items.push(requestJson(request));
    }
    Json output = Json::object();
    output.add("id", text(id));
    output.add("role", text(toString(role)));
    output.add("vehicleType", text(toString(type)));
    output.add("discipline", text("FIFO"));
    output.add("frontToRear", std::move(items));
    return output;
}

Json stateJson(const ParkingSystem& system) {
    Json slots = Json::array();
    for (const ParkingNode& node : system.graph().nodes()) {
        if (node.type != NodeType::Slot) {
            continue;
        }
        Json slot = Json::object();
        slot.add("slotId", text(node.id));
        slot.add("label", text(node.label));
        slot.add("zone", text(toString(node.zone)));
        slot.add("vehicleType", text(toString(node.acceptedVehicle)));
        slot.add("laneId", text(node.laneId));
        slot.add("depthFromExit", integer(node.depthFromExit));
        slot.add("enabled", boolean(node.enabled));
        slot.add("occupied", boolean(!node.occupiedCardId.empty()));
        slot.add("occupiedCardId", text(node.occupiedCardId));
        slots.push(std::move(slot));
    }

    Json sessions = Json::array();
    for (const ParkingSession& session : system.activeSessions()) {
        sessions.push(sessionJson(session));
    }

    Json queues = Json::array();
    queues.push(laneJson("WAIT-STUDENT-MOTORCYCLE",
                         UserRole::Student,
                         VehicleType::Motorcycle,
                         system.waitingRequests(UserRole::Student,
                                                VehicleType::Motorcycle)));
    queues.push(laneJson("WAIT-STUDENT-CAR",
                         UserRole::Student,
                         VehicleType::Car,
                         system.waitingRequests(UserRole::Student, VehicleType::Car)));
    queues.push(laneJson("WAIT-LECTURER-MOTORCYCLE",
                         UserRole::Lecturer,
                         VehicleType::Motorcycle,
                         system.waitingRequests(UserRole::Lecturer,
                                                VehicleType::Motorcycle)));
    queues.push(laneJson("WAIT-LECTURER-CAR",
                         UserRole::Lecturer,
                         VehicleType::Car,
                         system.waitingRequests(UserRole::Lecturer, VehicleType::Car)));

    Json holding = Json::array();
    for (const auto type : {VehicleType::Motorcycle, VehicleType::Car}) {
        Json lane = Json::object();
        lane.add("vehicleType", text(toString(type)));
        lane.add("discipline", text("FIFO"));
        lane.add("frontToRear", stringArray(system.holdingCards(type)));
        holding.push(std::move(lane));
    }

    const ParkingHashStatistics hash = system.hashStatistics();
    Json hashTables = Json::object();
    hashTables.add("sessionsByCard", hashIndexJson(hash.sessionsByCard));
    hashTables.add("cardByPlate", hashIndexJson(hash.cardByPlate));

    const std::vector<std::string> errors = system.validateInvariants();
    Json invariants = Json::object();
    invariants.add("passed", boolean(errors.empty()));
    invariants.add("violations", stringArray(errors));

    Json output = Json::object();
    output.add("statistics", statisticsJson(system.statistics()));
    output.add("slots", std::move(slots));
    output.add("activeSessions", std::move(sessions));
    output.add("waitingQueues", std::move(queues));
    output.add("holdingQueues", std::move(holding));
    output.add("hashTables", std::move(hashTables));
    output.add("pendingRelocation",
               system.pendingRelocation().has_value()
                   ? relocationPlanJson(*system.pendingRelocation())
                   : Json::null());
    output.add("invariants", std::move(invariants));
    return output;
}

struct EdgeRecord {
    std::string from;
    std::string to;
    std::int64_t distanceMeters{0};
    bool bidirectional{true};
    bool enabled{true};
};

bool parseBoolean(const std::string& value) {
    const std::string normalized = toUpperAscii(trim(value));
    if (normalized == "TRUE" || normalized == "1") {
        return true;
    }
    if (normalized == "FALSE" || normalized == "0") {
        return false;
    }
    throw std::runtime_error("Invalid Boolean value in edges.csv: " + value);
}

std::vector<EdgeRecord> loadEdgeEvidence(const std::filesystem::path& fileName) {
    std::ifstream input(fileName);
    if (!input) {
        throw std::runtime_error("Unable to open the edge file for evidence export: " +
                                 fileName.string());
    }
    std::vector<EdgeRecord> edges;
    std::string line;
    bool firstLine = true;
    while (std::getline(input, line)) {
        if (firstLine) {
            firstLine = false;
            continue;
        }
        if (trim(line).empty()) {
            continue;
        }
        const std::vector<std::string> fields = DataLoader::parseCsvLine(line);
        if (fields.size() != 5U) {
            throw std::runtime_error("An edges.csv row does not contain five columns: " + line);
        }
        std::size_t consumed = 0;
        const std::int64_t distance = std::stoll(trim(fields[2]), &consumed);
        if (consumed != trim(fields[2]).size() || distance < 0) {
            throw std::runtime_error("Invalid edge weight: " + fields[2]);
        }
        edges.push_back(EdgeRecord{trim(fields[0]),
                                   trim(fields[1]),
                                   distance,
                                   parseBoolean(fields[3]),
                                   parseBoolean(fields[4])});
    }
    return edges;
}

std::pair<int, int> nodePosition(const ParkingNode& node) {
    if (node.id == "GATE_A") return {90, 150};
    if (node.id == "GATE_B") return {90, 540};
    if (node.id == "J0") return {230, 345};
    if (node.id == "JS") return {390, 110};
    if (node.id == "JL") return {390, 345};
    if (node.id == "JC") return {390, 580};

    int y = 580;
    if (node.laneId == "SM-A") y = 60;
    else if (node.laneId == "LM-A") y = 270;
    else if (node.laneId == "SC-A") y = 500;
    else if (node.laneId == "LC-A") y = 650;
    const int x = 550 + std::max(0, node.depthFromExit - 1) * 105;
    return {x, y};
}

struct EdgeViewPosition {
    int labelX{0};
    int labelY{0};
    std::optional<int> controlX;
    std::optional<int> controlY;
};

EdgeViewPosition edgeViewPosition(std::size_t index) {
    const std::vector<EdgeViewPosition> positions = {
        {145, 245, std::nullopt, std::nullopt},
        {145, 455, std::nullopt, std::nullopt},
        {320, 125, 330, 85},
        {300, 205, std::nullopt, std::nullopt},
        {310, 335, std::nullopt, std::nullopt},
        {300, 485, std::nullopt, std::nullopt},
        {465, 70, std::nullopt, std::nullopt},
        {500, 95, std::nullopt, std::nullopt},
        {530, 125, std::nullopt, std::nullopt},
        {465, 300, std::nullopt, std::nullopt},
        {500, 318, std::nullopt, std::nullopt},
        {535, 342, std::nullopt, std::nullopt},
        {570, 368, std::nullopt, std::nullopt},
        {480, 535, std::nullopt, std::nullopt},
        {535, 548, std::nullopt, std::nullopt},
        {480, 615, std::nullopt, std::nullopt},
        {535, 610, std::nullopt, std::nullopt}};
    if (index >= positions.size()) {
        throw std::runtime_error("Edge evidence is missing label coordinates");
    }
    return positions[index];
}

Json graphJson(const ParkingSystem& system,
               const std::vector<EdgeRecord>& edges) {
    Json nodes = Json::array();
    for (const ParkingNode& node : system.graph().nodes()) {
        const auto position = nodePosition(node);
        Json view = Json::object();
        view.add("x", integer(position.first));
        view.add("y", integer(position.second));

        Json item = Json::object();
        item.add("id", text(node.id));
        item.add("label", text(node.label));
        item.add("type", text(toString(node.type)));
        item.add("zone", text(toString(node.zone)));
        item.add("vehicleType", text(toString(node.acceptedVehicle)));
        item.add("laneId", text(node.laneId));
        item.add("depthFromExit", integer(node.depthFromExit));
        item.add("enabled", boolean(node.enabled));
        item.add("view", std::move(view));
        nodes.push(std::move(item));
    }

    Json edgeItems = Json::array();
    std::size_t directedCount = 0;
    for (std::size_t index = 0; index < edges.size(); ++index) {
        const EdgeRecord& edge = edges[index];
        const EdgeViewPosition position = edgeViewPosition(index);
        Json view = Json::object();
        view.add("labelX", integer(position.labelX));
        view.add("labelY", integer(position.labelY));
        view.add("controlX",
                 position.controlX.has_value() ? integer(*position.controlX) : Json::null());
        view.add("controlY",
                 position.controlY.has_value() ? integer(*position.controlY) : Json::null());
        Json item = Json::object();
        item.add("id", text("E" + std::to_string(index + 1U)));
        item.add("from", text(edge.from));
        item.add("to", text(edge.to));
        item.add("distanceMeters", integer(edge.distanceMeters));
        item.add("bidirectional", boolean(edge.bidirectional));
        item.add("enabled", boolean(edge.enabled));
        item.add("view", std::move(view));
        edgeItems.push(std::move(item));
        directedCount += edge.bidirectional ? 2U : 1U;
    }
    if (directedCount != system.graph().edgeCount()) {
        throw std::runtime_error("The directed-arc count in edges.csv does not match ParkingGraph");
    }

    Json output = Json::object();
    output.add("nodeCount", integer(static_cast<std::int64_t>(system.graph().nodeCount())));
    output.add("edgeRecordCount", integer(static_cast<std::int64_t>(edges.size())));
    output.add("directedArcCount", integer(static_cast<std::int64_t>(directedCount)));
    output.add("weightUnit", text("meter"));
    output.add("nodes", std::move(nodes));
    output.add("edges", std::move(edgeItems));
    return output;
}

struct EventRecord {
    std::uint64_t sequence{0};
    std::uint64_t logicalStep{0};
    std::optional<Timestamp> timestamp;
    std::string eventType;
    std::string title;
    std::string description;
    Json input;
    Json output;
    std::vector<std::string> affectedEntities;
    Json beforeState;
    Json afterState;
};

Json eventJson(const EventRecord& event) {
    Json output = Json::object();
    output.add("sequence", integer(static_cast<std::int64_t>(event.sequence)));
    output.add("logicalStep", integer(static_cast<std::int64_t>(event.logicalStep)));
    output.add("timestamp",
               event.timestamp.has_value() ? timestampJson(*event.timestamp) : Json::null());
    output.add("eventType", text(event.eventType));
    output.add("title", text(event.title));
    output.add("description", text(event.description));
    output.add("input", event.input);
    output.add("output", event.output);
    output.add("affectedEntities", stringArray(event.affectedEntities));
    output.add("beforeState", event.beforeState);
    output.add("afterState", event.afterState);
    return output;
}

VehicleRequest makeRequest(std::string card,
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

std::string evidenceUnescape(const std::string& value) {
    std::string output;
    output.reserve(value.size());
    bool escaped = false;
    for (const char character : value) {
        if (!escaped && character == '\\') {
            escaped = true;
            continue;
        }
        if (escaped) {
            if (character == 'n') output.push_back('\n');
            else if (character == 'r') output.push_back('\r');
            else if (character == 't') output.push_back('\t');
            else if (character == '\\') output.push_back('\\');
            else throw std::runtime_error("Invalid escape sequence in test evidence");
            escaped = false;
        } else {
            output.push_back(character);
        }
    }
    if (escaped) {
        throw std::runtime_error("Truncated escape sequence in test evidence");
    }
    return output;
}

struct TestCaseReceipt {
    bool passed{false};
    std::string name;
    std::string detail;
};

struct TestReceipt {
    std::string suite;
    std::string instrumentation;
    std::string compiler;
    std::int64_t generatedAtUnix{0};
    std::size_t passed{0};
    std::size_t failed{0};
    std::vector<TestCaseReceipt> cases;
};

std::size_t parseSize(const std::string& value, const std::string& field) {
    std::size_t consumed = 0;
    const unsigned long long parsed = std::stoull(value, &consumed);
    if (consumed != value.size() ||
        parsed > static_cast<unsigned long long>(std::numeric_limits<std::size_t>::max())) {
        throw std::runtime_error("Invalid number in test evidence: " + field);
    }
    return static_cast<std::size_t>(parsed);
}

TestReceipt readTestReceipt(const std::filesystem::path& fileName,
                            const std::string& expectedSuite) {
    std::ifstream input(fileName);
    if (!input) {
        throw std::runtime_error("Unable to open test evidence: " + fileName.string());
    }
    std::string line;
    if (!std::getline(input, line) || line != "SMART_PARKING_TEST_EVIDENCE_V2") {
        throw std::runtime_error("Invalid test-evidence header");
    }

    TestReceipt receipt;
    bool producerValid = false;
    bool ended = false;
    std::optional<std::size_t> declaredPassed;
    std::optional<std::size_t> declaredFailed;
    while (std::getline(input, line)) {
        if (line == "END") {
            ended = true;
            break;
        }
        const std::size_t equals = line.find('=');
        if (equals == std::string::npos) {
            throw std::runtime_error("A test-evidence row does not contain '='");
        }
        const std::string key = line.substr(0, equals);
        const std::string value = line.substr(equals + 1U);
        if (key == "producer") {
            producerValid = value == "smart_parking_tests";
        } else if (key == "suite") {
            receipt.suite = value;
        } else if (key == "instrumentation") {
            receipt.instrumentation = value;
        } else if (key == "compiler") {
            receipt.compiler = evidenceUnescape(value);
        } else if (key == "generated_at_unix") {
            std::size_t consumed = 0;
            receipt.generatedAtUnix = std::stoll(value, &consumed);
            if (consumed != value.size()) {
                throw std::runtime_error("Invalid generated_at_unix value");
            }
        } else if (key == "passed") {
            declaredPassed = parseSize(value, key);
        } else if (key == "failed") {
            declaredFailed = parseSize(value, key);
        } else if (key == "case") {
            const std::size_t firstTab = value.find('\t');
            const std::size_t secondTab =
                firstTab == std::string::npos ? std::string::npos
                                               : value.find('\t', firstTab + 1U);
            if (firstTab == std::string::npos || secondTab == std::string::npos) {
                throw std::runtime_error("A test-evidence case is missing columns");
            }
            const std::string status = value.substr(0, firstTab);
            if (status != "PASS" && status != "FAIL") {
                throw std::runtime_error("Invalid test-evidence case status");
            }
            receipt.cases.push_back(TestCaseReceipt{
                status == "PASS",
                evidenceUnescape(value.substr(firstTab + 1U, secondTab - firstTab - 1U)),
                evidenceUnescape(value.substr(secondTab + 1U))});
        } else {
            throw std::runtime_error("Unsupported test-evidence field: " + key);
        }
    }

    if (!ended || !producerValid || receipt.suite != expectedSuite ||
        !declaredPassed.has_value() || !declaredFailed.has_value() ||
        receipt.instrumentation.empty() || receipt.compiler.empty() ||
        receipt.generatedAtUnix <= 0) {
        throw std::runtime_error("Test evidence is missing required metadata");
    }
    if (expectedSuite == "SANITIZER" && receipt.instrumentation != "ASAN_UBSAN") {
        throw std::runtime_error("SANITIZER evidence lacks an instrumentation attestation");
    }
    const std::size_t actualPassed = static_cast<std::size_t>(std::count_if(
        receipt.cases.begin(), receipt.cases.end(),
        [](const TestCaseReceipt& item) { return item.passed; }));
    const std::size_t actualFailed = receipt.cases.size() - actualPassed;
    if (actualPassed != *declaredPassed || actualFailed != *declaredFailed) {
        throw std::runtime_error("The test-evidence totals do not match the case list");
    }
    receipt.passed = actualPassed;
    receipt.failed = actualFailed;
    return receipt;
}

Json testReceiptJson(const TestReceipt& receipt,
                     const std::filesystem::path& sourceFile) {
    Json cases = Json::array();
    for (const TestCaseReceipt& item : receipt.cases) {
        Json testCase = Json::object();
        testCase.add("name", text(item.name));
        testCase.add("status", text(item.passed ? "PASS" : "FAIL"));
        testCase.add("detail", text(item.detail));
        cases.push(std::move(testCase));
    }

    Json output = Json::object();
    output.add("status", text(receipt.failed == 0U ? "PASS" : "FAIL"));
    output.add("source", text(sourceFile.filename().generic_string()));
    output.add("producer", text("smart_parking_tests"));
    output.add("suite", text(receipt.suite));
    output.add("instrumentation", text(receipt.instrumentation));
    output.add("compiler", text(receipt.compiler));
    output.add("generatedAtUnix", integer(receipt.generatedAtUnix));
    output.add("passed", integer(static_cast<std::int64_t>(receipt.passed)));
    output.add("failed", integer(static_cast<std::int64_t>(receipt.failed)));
    output.add("cases", std::move(cases));
    return output;
}

Json unavailableVerification(const std::string& reason) {
    Json output = Json::object();
    output.add("status", text("NOT_PROVIDED"));
    output.add("reason", text(reason));
    return output;
}

struct StackStepRecord {
    std::uint64_t sequence{0};
    std::string operation;
    BlockerMove operand;
    std::vector<BlockerMove> beforeTopToBottom;
    std::vector<BlockerMove> afterTopToBottom;
};

Json stackStepJson(const StackStepRecord& step) {
    Json output = Json::object();
    output.add("sequence", integer(static_cast<std::int64_t>(step.sequence)));
    output.add("operation", text(step.operation));
    output.add("operand", blockerJson(step.operand));
    output.add("beforeTopToBottom", blockersJson(step.beforeTopToBottom));
    output.add("afterTopToBottom", blockersJson(step.afterTopToBottom));
    return output;
}

std::vector<StackStepRecord> traceStack(const RelocationPlan& plan) {
    ds::LinkedStack<BlockerMove> stack;
    std::vector<BlockerMove> view;
    std::vector<StackStepRecord> steps;
    std::uint64_t sequence = 1;

    for (const BlockerMove& blocker : plan.temporaryRemovalOrder) {
        const std::vector<BlockerMove> before = view;
        stack.push(blocker);
        view.insert(view.begin(), blocker);
        steps.push_back(StackStepRecord{sequence++, "PUSH", blocker, before, view});
    }
    for (const BlockerMove& expected : plan.restoreOrder) {
        const std::vector<BlockerMove> before = view;
        const std::optional<BlockerMove> popped = stack.pop();
        if (!popped.has_value() || popped->cardId != expected.cardId ||
            popped->slotId != expected.slotId || view.empty()) {
            throw std::runtime_error("The stack trace does not match the core RelocationPlan");
        }
        view.erase(view.begin());
        steps.push_back(StackStepRecord{sequence++, "POP", *popped, before, view});
    }
    if (!stack.empty() || !view.empty()) {
        throw std::runtime_error("Stack evidence is not empty after the pop sequence");
    }
    return steps;
}

Json plateMatchesJson(const std::vector<PlateMatch>& matches) {
    Json output = Json::array();
    for (std::size_t index = 0; index < matches.size(); ++index) {
        const PlateMatch& match = matches[index];
        Json item = Json::object();
        item.add("rank", integer(static_cast<std::int64_t>(index + 1U)));
        item.add("plate", text(match.plate));
        item.add("cardId", text(match.cardId));
        item.add("slotId", text(match.slotId));
        item.add("editDistance", integer(match.editDistance));
        item.add("similarity", Json::numberValue(match.similarity));
        output.push(std::move(item));
    }
    return output;
}

Json objectWithPhaseChain(const std::vector<std::string>& phases) {
    Json output = Json::object();
    output.add("phaseChain", stringArray(phases));
    return output;
}

void writeAtomically(const std::filesystem::path& outputFile, const Json& document) {
    if (outputFile.empty()) {
        throw std::invalid_argument("The demo.json path must not be empty");
    }
    if (outputFile.has_parent_path()) {
        std::filesystem::create_directories(outputFile.parent_path());
    }
    std::filesystem::path temporary = outputFile;
    temporary += ".tmp";
    {
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        if (!output) {
            throw std::runtime_error("Unable to create the temporary JSON file: " + temporary.string());
        }
        writeJson(output, document);
        output << '\n';
        output.flush();
        if (!output) {
            throw std::runtime_error("Writing demo.json failed");
        }
    }
#if defined(_WIN32)
    if (MoveFileExW(temporary.c_str(), outputFile.c_str(),
                    MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) == 0) {
        const std::error_code error(
            static_cast<int>(GetLastError()), std::system_category());
        std::filesystem::remove(temporary);
        throw std::runtime_error("Unable to publish demo.json: " + error.message());
    }
#else
    std::error_code error;
    std::filesystem::rename(temporary, outputFile, error);
    if (error) {
        std::filesystem::remove(temporary);
        throw std::runtime_error("Unable to publish demo.json: " + error.message());
    }
#endif
}

}  // namespace

DemoExportResult exportCanonicalDemo(const DemoExportRequest& request) {
    ParkingSystem system;
    system.loadMap(joinPath(request.dataDirectory, "nodes.csv"),
                   joinPath(request.dataDirectory, "edges.csv"));
    system.loadFeePolicy(joinPath(request.dataDirectory, "fees.cfg"));

    // 2026-07-16 08:00:00 Asia/Ho_Chi_Minh (UTC+07:00), independent of host TZ.
    constexpr Timestamp start = 1784163600;
    const Json initialState = stateJson(system);
    const std::vector<EdgeRecord> edges =
        loadEdgeEvidence(request.dataDirectory / "edges.csv");

    std::vector<EventRecord> events;
    std::uint64_t nextSequence = 1;
    std::uint64_t nextStep = 1;
    const auto appendEvent = [&](std::optional<Timestamp> timestamp,
                                 std::string eventType,
                                 std::string titleValue,
                                 std::string description,
                                 Json input,
                                 Json output,
                                 std::vector<std::string> affected,
                                 Json before,
                                 Json after) {
        events.push_back(EventRecord{nextSequence++,
                                     nextStep++,
                                     timestamp,
                                     std::move(eventType),
                                     std::move(titleValue),
                                     std::move(description),
                                     std::move(input),
                                     std::move(output),
                                     std::move(affected),
                                     std::move(before),
                                     std::move(after)});
    };

    const RouteResult bfs = system.graph().bfsToNearestSlot(
        "GATE_A", Zone::Lecturer, VehicleType::Motorcycle);
    const RouteResult dijkstra = system.graph().shortestPathToNearestSlot(
        "GATE_A", Zone::Lecturer, VehicleType::Motorcycle);
    Json routeInput = Json::object();
    routeInput.add("gateId", text("GATE_A"));
    routeInput.add("destinationZone", text(toString(Zone::Lecturer)));
    routeInput.add("vehicleType", text(toString(VehicleType::Motorcycle)));
    Json routeOutput = Json::object();
    routeOutput.add("bfs", routeJson(bfs));
    routeOutput.add("dijkstra", routeJson(dijkstra));
    routeOutput.add("interpretation",
                    text("BFS minimizes edge count; Dijkstra minimizes total non-negative weight."));
    appendEvent(start,
                "ROUTE_COMPARISON",
                "BFS and Dijkstra comparison",
                "ParkingGraph returns both routes before the parking state changes.",
                std::move(routeInput),
                routeOutput,
                {"GATE_A", bfs.destinationSlotId, dijkstra.destinationSlotId},
                initialState,
                initialState);

    std::vector<VehicleRequest> arrivals = {
        makeRequest("GV001", "51-F1.888.01", UserRole::Lecturer,
                    VehicleType::Motorcycle, start),
        makeRequest("GV002", "51-F1.888.02", UserRole::Lecturer,
                    VehicleType::Motorcycle, start + 60),
        makeRequest("SV001", "59-Y2.222.01", UserRole::Student,
                    VehicleType::Motorcycle, start + 120),
        makeRequest("SV002", "60-B3.333.02", UserRole::Student,
                    VehicleType::Motorcycle, start + 180),
        makeRequest("SV003", "59-X1.123.55", UserRole::Student,
                    VehicleType::Motorcycle, start + 240),
        makeRequest("SV-OVER", "59-X1.123.45", UserRole::Student,
                    VehicleType::Motorcycle, start + 300),
        makeRequest("SV-OVER2", "59-X1.123.46", UserRole::Student,
                    VehicleType::Motorcycle, start + 330),
        makeRequest("SV-WAIT", "59-X1.123.47", UserRole::Student,
                    VehicleType::Motorcycle, start + 360)};

    Json checkIns = Json::array();
    for (VehicleRequest& arrival : arrivals) {
        const Json before = stateJson(system);
        const CheckInResult result = system.checkIn(arrival);
        const Json after = stateJson(system);
        Json evidence = Json::object();
        evidence.add("request", requestJson(arrival));
        evidence.add("result", checkInResultJson(result));
        checkIns.push(evidence);
        appendEvent(arrival.requestedAt,
                    "CHECK_IN",
                    "Check-in " + arrival.cardId,
                    "ParkingSystem performs validation, routing, decision, and commit operations in C++17.",
                    requestJson(arrival),
                    checkInResultJson(result),
                    {arrival.cardId, arrival.plate, result.slotId},
                    before,
                    after);
    }

    const auto lookup = system.findSession("SV-OVER");
    if (!lookup.has_value()) {
        throw std::runtime_error("The SV-OVER hash lookup failed in the evidence scenario");
    }
    Json hashInput = Json::object();
    hashInput.add("cardId", text("SV-OVER"));
    Json hashOutput = Json::object();
    hashOutput.add("found", boolean(true));
    hashOutput.add("session", sessionJson(*lookup));
    const Json hashState = stateJson(system);
    appendEvent(start + 361,
                "HASH_LOOKUP",
                "Hash-table lookup by card ID",
                "The result is a session copy returned by the C++ sessionsByCard_ index.",
                std::move(hashInput),
                std::move(hashOutput),
                {"SV-OVER", lookup->plate, lookup->slotId},
                hashState,
                hashState);

    VehicleRequest lecturer = makeRequest("GV003", "51-F1.888.03", UserRole::Lecturer,
                                          VehicleType::Motorcycle, start + 420);
    const Json lecturerBefore = stateJson(system);
    const CheckInResult lecturerResult = system.checkIn(lecturer);
    const Json lecturerAfter = stateJson(system);
    if (!lecturerResult.relocation.has_value()) {
        throw std::runtime_error("The evidence scenario did not create a relocation plan");
    }
    appendEvent(lecturer.requestedAt,
                "RELOCATION_PLAN",
                "Min-Heap selects an overflow vehicle; Stack builds the plan",
                "The core selects the earliest eligible student overflow vehicle and produces the LM-A push/pop order.",
                requestJson(lecturer),
                checkInResultJson(lecturerResult),
                {lecturer.cardId,
                 lecturerResult.relocation->targetStudentCardId,
                 lecturerResult.relocation->targetSlotId,
                 lecturerResult.relocation->planId},
                lecturerBefore,
                lecturerAfter);

    const RelocationPlan relocationPlan = *lecturerResult.relocation;
    const std::vector<StackStepRecord> stackSteps = traceStack(relocationPlan);
    for (const StackStepRecord& step : stackSteps) {
        Json stackInput = Json::object();
        stackInput.add("planId", text(relocationPlan.planId));
        stackInput.add("operation", text(step.operation));
        stackInput.add("operand", blockerJson(step.operand));
        Json stackOutput = Json::object();
        stackOutput.add("discipline", text("LIFO"));
        stackOutput.add("beforeTopToBottom", blockersJson(step.beforeTopToBottom));
        stackOutput.add("afterTopToBottom", blockersJson(step.afterTopToBottom));
        appendEvent(start + 421 + static_cast<Timestamp>(step.sequence),
                    "STACK_" + step.operation,
                    step.operation + " " + step.operand.slotId,
                    "C++ generates this visualization step with LinkedStack from the actual RelocationPlan.",
                    std::move(stackInput),
                    std::move(stackOutput),
                    {relocationPlan.planId, step.operand.cardId, step.operand.slotId},
                    lecturerAfter,
                    lecturerAfter);
    }

    const Json relocationBefore = stateJson(system);
    const RelocationResult relocationResult =
        system.confirmRelocation(relocationPlan.planId, start + 430);
    const Json relocationAfter = stateJson(system);
    if (!relocationResult.success) {
        throw std::runtime_error("Relocation confirmation failed in the evidence scenario");
    }
    Json relocationInput = Json::object();
    relocationInput.add("planId", text(relocationPlan.planId));
    relocationInput.add("confirmedAt", timestampJson(start + 430));
    appendEvent(start + 430,
                "RELOCATION_COMMIT",
                "Confirm relocation and commit state",
                "ParkingSystem moves the overflow vehicle to holding and assigns LM03 to the lecturer.",
                std::move(relocationInput),
                relocationResultJson(relocationResult),
                {relocationPlan.planId,
                 relocationResult.movedStudentCardId,
                 relocationResult.lecturerCardId,
                 relocationResult.lecturerSlotId},
                relocationBefore,
                relocationAfter);

    const std::filesystem::path cameraLogFile =
        joinPath(request.dataDirectory, "camera_logs.csv");
    const std::vector<CameraReading> readings =
        DataLoader::loadCameraReadings(cameraLogFile.string());
    if (readings.empty()) {
        throw std::runtime_error("camera_logs.csv contains no reading for evidence export");
    }
    const std::string noisyPlate = readings.front().recognizedPlate;
    const std::vector<PlateMatch> matches = system.fuzzySearch(noisyPlate, 3);
    Json fuzzyInput = Json::object();
    fuzzyInput.add("cameraId", text(readings.front().cameraId));
    fuzzyInput.add("rawQuery", text(noisyPlate));
    fuzzyInput.add("limit", integer(3));
    Json fuzzyOutput = Json::object();
    fuzzyOutput.add("normalizedQuery", text(normalizePlate(noisyPlate)));
    fuzzyOutput.add("algorithm", text("LEVENSHTEIN"));
    fuzzyOutput.add("matches", plateMatchesJson(matches));
    const Json fuzzyState = stateJson(system);
    const Timestamp fuzzyObservedAt =
        parseVietnamTime(firstCameraTimestampText(cameraLogFile));
    appendEvent(fuzzyObservedAt,
                "FUZZY_SEARCH",
                "Camera OCR and top-three fuzzy search",
                "The C++ FuzzySearch module returns every Levenshtein distance and rank.",
                fuzzyInput,
                fuzzyOutput,
                {readings.front().cameraId, noisyPlate},
                fuzzyState,
                fuzzyState);

    Json checkOuts = Json::array();
    const auto runCheckOut = [&](const std::string& cardId, Timestamp exitTime) {
        const Json before = stateJson(system);
        const CheckOutResult result = system.checkOut(cardId, exitTime);
        const Json after = stateJson(system);
        Json input = Json::object();
        input.add("cardId", text(cardId));
        input.add("exitTime", timestampJson(exitTime));
        Json evidence = Json::object();
        evidence.add("input", input);
        evidence.add("result", checkOutResultJson(result));
        checkOuts.push(evidence);
        appendEvent(exitTime,
                    "CHECK_OUT",
                    "Check-out " + cardId,
                    "C++ calculates the fee, releases the slot, and prioritizes holding before the waiting queue.",
                    std::move(input),
                    checkOutResultJson(result),
                    {cardId, result.releasedSlotId},
                    before,
                    after);
    };
    runCheckOut("SV001", start + 120 + 61 * 60);
    runCheckOut("SV002", start + 180 + 62 * 60);

    const std::vector<HistoryEntry> historyBefore = system.historyInsertionOrder();
    const std::vector<HistoryEntry> historyAfter = system.historySortedByFeeDescending();
    Json sortInput = Json::object();
    sortInput.add("algorithm", text("MERGE_SORT"));
    sortInput.add("criterion", text("feeVnd descending, then history id ascending"));
    sortInput.add("before", historyJson(historyBefore));
    Json sortOutput = Json::object();
    sortOutput.add("after", historyJson(historyAfter));
    sortOutput.add("timeComplexity", text("O(n log n)"));
    sortOutput.add("auxiliarySpace", text("O(n)"));
    const Json sortState = stateJson(system);
    appendEvent(start + 4200,
                "MERGE_SORT",
                "Sort history by descending fee",
                "The after array is returned directly by the C++ historySortedByFeeDescending() function.",
                sortInput,
                sortOutput,
                {"PARKING_HISTORY"},
                sortState,
                sortState);

    const std::vector<std::string> invariantErrors = system.validateInvariants();
    const Json finalState = stateJson(system);
    Json invariantOutput = Json::object();
    invariantOutput.add("passed", boolean(invariantErrors.empty()));
    invariantOutput.add("violations", stringArray(invariantErrors));
    invariantOutput.add("checkedBy", text("ParkingSystem::validateInvariants"));
    appendEvent(start + 4201,
                "INVARIANT_CHECK",
                "Validate final scenario invariants",
                "The result comes from validateInvariants(); an empty violation list means PASS.",
                objectWithPhaseChain({"Inspect", "Validate"}),
                invariantOutput,
                {"PARKING_SYSTEM"},
                finalState,
                finalState);

    Json eventItems = Json::array();
    for (const EventRecord& event : events) {
        eventItems.push(eventJson(event));
    }

    Json stackItems = Json::array();
    for (const StackStepRecord& step : stackSteps) {
        stackItems.push(stackStepJson(step));
    }

    Json routeComparison = Json::object();
    routeComparison.add("query", text("GATE_A -> nearest lecturer motorcycle slot"));
    routeComparison.add("bfs", routeJson(bfs));
    routeComparison.add("dijkstra", routeJson(dijkstra));
    routeComparison.add("bfsGuarantee", text("Minimum number of edges"));
    routeComparison.add("dijkstraGuarantee",
                        text("Minimum total weight for non-negative edges"));

    Json fuzzyEvidence = Json::object();
    fuzzyEvidence.add("rawQuery", text(noisyPlate));
    fuzzyEvidence.add("normalizedQuery", text(normalizePlate(noisyPlate)));
    fuzzyEvidence.add("algorithm", text("LEVENSHTEIN"));
    fuzzyEvidence.add("matches", plateMatchesJson(matches));

    Json sortEvidence = Json::object();
    sortEvidence.add("algorithm", text("MERGE_SORT"));
    sortEvidence.add("criterion", text("feeVnd descending, then history id ascending"));
    sortEvidence.add("timeComplexity", text("O(n log n)"));
    sortEvidence.add("auxiliarySpace", text("O(n)"));
    sortEvidence.add("before", historyJson(historyBefore));
    sortEvidence.add("after", historyJson(historyAfter));

    Json algorithms = Json::object();
    algorithms.add("routeComparison", std::move(routeComparison));
    algorithms.add("fuzzySearch", std::move(fuzzyEvidence));
    algorithms.add("mergeSort", std::move(sortEvidence));

    Json relocationStack = Json::object();
    relocationStack.add("planId", text(relocationPlan.planId));
    relocationStack.add("discipline", text("LIFO"));
    relocationStack.add("source", text("RelocationPlan generated by ParkingSystem"));
    relocationStack.add("steps", std::move(stackItems));

    Json structures = Json::object();
    structures.add("relocationStack", std::move(relocationStack));
    structures.add("finalWaitingQueues", stateJson(system));

    Json business = Json::object();
    business.add("checkIns", std::move(checkIns));
    business.add("checkOuts", std::move(checkOuts));
    business.add("initialState", initialState);
    business.add("finalState", finalState);
    business.add("feePolicy", [&] {
        Json policy = Json::object();
        policy.add("motorcyclePerStartedHourVnd",
                   integer(system.feePolicy().motorcyclePerStartedHour));
        policy.add("carPerStartedHourVnd",
                   integer(system.feePolicy().carPerStartedHour));
        return policy;
    }());

    bool unitAccepted = false;
    bool sanitizerAccepted = false;
    Json unitVerification = unavailableVerification(
        "No receipt was provided from a smart_parking_tests run.");
    if (request.unitTestEvidenceFile.has_value()) {
        const TestReceipt receipt = readTestReceipt(*request.unitTestEvidenceFile, "UNIT");
        unitVerification = testReceiptJson(receipt, *request.unitTestEvidenceFile);
        unitAccepted = true;
    }
    Json sanitizerVerification = unavailableVerification(
        "No completed sanitizer receipt was provided by the C++ test binary.");
    if (request.sanitizerEvidenceFile.has_value()) {
        const TestReceipt receipt =
            readTestReceipt(*request.sanitizerEvidenceFile, "SANITIZER");
        sanitizerVerification = testReceiptJson(receipt, *request.sanitizerEvidenceFile);
        sanitizerAccepted = true;
    }

    Json buildVerification = Json::object();
    buildVerification.add("status", text(unitAccepted ? "PASS" : "NOT_PROVIDED"));
    buildVerification.add(
        "basis",
        text(unitAccepted
                 ? "The receipt is created only after the C++ smart_parking_tests binary builds and runs."
                 : "No C++ receipt is available from which to infer build status."));
    Json finalInvariant = Json::object();
    finalInvariant.add("status", text(invariantErrors.empty() ? "PASS" : "FAIL"));
    finalInvariant.add("violations", stringArray(invariantErrors));
    finalInvariant.add("producer", text("ParkingSystem::validateInvariants"));

    Json verification = Json::object();
    verification.add("label", text("Evidence generated by a C++ run"));
    verification.add("build", std::move(buildVerification));
    verification.add("unitTests", std::move(unitVerification));
    verification.add("sanitizer", std::move(sanitizerVerification));
    verification.add("finalInvariant", std::move(finalInvariant));

    Json team = Json::array();
    const std::vector<std::pair<std::string, std::string>> members = {
        {"Group 08 project team", "Roster withheld in public edition"}};
    for (std::size_t index = 0; index < members.size(); ++index) {
        Json member = Json::object();
        member.add("order", integer(static_cast<std::int64_t>(index + 1U)));
        member.add("name", text(members[index].first));
        member.add("studentId", text(members[index].second));
        member.add("role", text("Team attribution"));
        team.push(std::move(member));
    }

    const std::time_t now = std::chrono::system_clock::to_time_t(
        std::chrono::system_clock::now());
    Json generatedAt = Json::object();
    generatedAt.add("epochSeconds", integer(static_cast<std::int64_t>(now)));
    generatedAt.add("utc", text(formatUtc(now)));

    Json generator = Json::object();
    generator.add("language", text("C++17"));
    generator.add("executable", text("smart_parking"));
    generator.add("mode", text("--export-json"));

    Json project = Json::object();
    project.add("topicNumber", integer(11));
    project.add("title", text("Smart Campus Parking and Route Guidance"));
    project.add("course", text("Data Structures and Algorithms Laboratory"));
    project.add("class", text("24DTV_DKD2"));
    project.add("lecturer", text("Tran Tuan Kiet, M.Sc."));
    project.add("institution",
                text("VNUHCM - University of Science"));
    project.add("team", std::move(team));

    Json scenario = Json::object();
    scenario.add("id", text("DEFENSE-DEMO-01"));
    scenario.add("title", text("Reproducible academic demonstration scenario"));
    scenario.add("startedAt", timestampJson(start));
    scenario.add("eventCount", integer(static_cast<std::int64_t>(events.size())));
    scenario.add("clock", text("Fixed logical scenario time"));

    Json architecture = Json::object();
    architecture.add("pipeline",
                     stringArray({"C++17 Core",
                                  "C++ Demo Runner",
                                  "web/data/demo.json",
                                  "Static Web Visualizer"}));
    architecture.add("browserResponsibility",
                     text("Read, format, and replay evidence without executing domain logic."));
    architecture.add("serverResponsibility",
                     text("Python serves static files on the loopback interface only."));

    Json sourceFiles = stringArray({"data/nodes.csv",
                                    "data/edges.csv",
                                    "data/fees.cfg",
                                    "data/camera_logs.csv",
                                    "src/ParkingGraph.cpp",
                                    "src/ParkingSystem.cpp",
                                    "src/FuzzySearch.cpp",
                                    "src/FeeCalculator.cpp",
                                    "include/ds/HashTable.hpp",
                                    "include/ds/LinkedQueue.hpp",
                                    "include/ds/LinkedStack.hpp",
                                    "include/ds/BinaryMinHeap.hpp",
                                    "include/ds/MergeSort.hpp"});

    Json document = Json::object();
    document.add("schemaVersion", text("1.0.0"));
    document.add("generatedAt", std::move(generatedAt));
    document.add("generator", std::move(generator));
    document.add("sourceFiles", std::move(sourceFiles));
    document.add("project", std::move(project));
    document.add("scenario", std::move(scenario));
    document.add("architecture", std::move(architecture));
    document.add("graph", graphJson(system, edges));
    document.add("algorithms", std::move(algorithms));
    document.add("structures", std::move(structures));
    document.add("business", std::move(business));
    document.add("events", std::move(eventItems));
    document.add("verification", std::move(verification));

    writeAtomically(request.outputFile, document);
    return DemoExportResult{request.outputFile,
                            events.size(),
                            invariantErrors,
                            unitAccepted,
                            sanitizerAccepted};
}

}  // namespace parking::evidence
