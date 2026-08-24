#include "services/ParkingSystem.hpp"

#include "domain/Types.hpp"
#include "ds/LinkedStack.hpp"
#include "ds/MergeSort.hpp"
#include "io/DataLoader.hpp"
#include "services/FuzzySearch.hpp"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace parking {

ParkingSystem::ParkingSystem()
    : sessionsByCard_(23), cardByPlate_(23), feeCalculator_(FeePolicy{}) {}

void ParkingSystem::loadMap(const std::string& nodesFile, const std::string& edgesFile) {
    if (!sessionsByCard_.empty() || waitingCount() != 0 || pendingRelocation_.has_value()) {
        throw std::logic_error("The map cannot be replaced while vehicles are active");
    }
    DataLoader::loadParkingMap(graph_, nodesFile, edgesFile);
}

void ParkingSystem::loadFeePolicy(const std::string& feeFile) {
    feeCalculator_.setPolicy(DataLoader::loadFeePolicy(feeFile));
}

ds::LinkedQueue<VehicleRequest>& ParkingSystem::waitingQueue(UserRole role,
                                                              VehicleType type) {
    if (role == UserRole::Lecturer) {
        return type == VehicleType::Car ? waitingLecturerCars_
                                        : waitingLecturerMotorcycles_;
    }
    return type == VehicleType::Car ? waitingStudentCars_ : waitingStudentMotorcycles_;
}

const ds::LinkedQueue<VehicleRequest>& ParkingSystem::waitingQueue(
    UserRole role,
    VehicleType type) const {
    if (role == UserRole::Lecturer) {
        return type == VehicleType::Car ? waitingLecturerCars_
                                        : waitingLecturerMotorcycles_;
    }
    return type == VehicleType::Car ? waitingStudentCars_ : waitingStudentMotorcycles_;
}

ds::LinkedQueue<std::string>& ParkingSystem::holdingQueue(VehicleType type) {
    return type == VehicleType::Car ? holdingCars_ : holdingMotorcycles_;
}

const ds::LinkedQueue<std::string>& ParkingSystem::holdingQueue(VehicleType type) const {
    return type == VehicleType::Car ? holdingCars_ : holdingMotorcycles_;
}

ParkingSystem::OverflowHeap& ParkingSystem::overflowHeap(VehicleType type) {
    return type == VehicleType::Car ? overflowCars_ : overflowMotorcycles_;
}

bool ParkingSystem::isQueued(const std::string& cardId, const std::string& plate) const {
    const auto matches = [&](const VehicleRequest& request) {
        return request.cardId == cardId || request.plate == plate;
    };
    if (waitingStudentMotorcycles_.any(matches) || waitingStudentCars_.any(matches) ||
        waitingLecturerMotorcycles_.any(matches) || waitingLecturerCars_.any(matches)) {
        return true;
    }
    return pendingRelocation_.has_value() &&
           (pendingRelocation_->lecturerRequest.cardId == cardId ||
            pendingRelocation_->lecturerRequest.plate == plate);
}

bool ParkingSystem::hasLecturerWaiting(VehicleType type) const {
    const bool hasPendingSameType =
        pendingRelocation_.has_value() &&
        pendingRelocation_->lecturerRequest.vehicleType == type;
    return hasPendingSameType || !waitingQueue(UserRole::Lecturer, type).empty();
}

RouteResult ParkingSystem::routeForZone(const VehicleRequest& request, Zone zone) const {
    return graph_.shortestPathToNearestSlot(request.gateId, zone, request.vehicleType);
}

CheckInResult ParkingSystem::parkRequest(const VehicleRequest& request,
                                         const RouteResult& route,
                                         bool overflow) {
    CheckInResult result;
    result.route = route;
    result.slotId = route.destinationSlotId;
    result.overflow = overflow;
    if (!route.found || route.destinationSlotId.empty()) {
        result.message = "No route leads to a compatible parking slot";
        return result;
    }
    if (!graph_.occupySlot(route.destinationSlotId, request.cardId)) {
        result.message = "The parking slot was assigned to another vehicle";
        return result;
    }

    ParkingSession session;
    session.cardId = request.cardId;
    session.plate = request.plate;
    session.role = request.role;
    session.vehicleType = request.vehicleType;
    session.gateId = request.gateId;
    session.entryTime = request.requestedAt;
    session.slotId = route.destinationSlotId;
    session.status = SessionStatus::Parked;
    session.overflow = overflow;
    session.sequence = request.sequence;

    if (!sessionsByCard_.insert(session.cardId, session)) {
        graph_.releaseSlot(route.destinationSlotId, request.cardId);
        result.message = "The card ID already exists in the hash table";
        return result;
    }
    if (!cardByPlate_.insert(session.plate, session.cardId)) {
        sessionsByCard_.erase(session.cardId);
        graph_.releaseSlot(route.destinationSlotId, request.cardId);
        result.message = "The license plate already exists in the hash table";
        return result;
    }

    if (overflow) {
        overflowHeap(request.vehicleType)
            .push(OverflowEntry{session.entryTime,
                                session.sequence,
                                session.cardId,
                                session.slotId,
                                session.vehicleType});
    }

    result.status = CheckInStatus::Parked;
    result.message = overflow
                         ? "Assigned an overflow slot in the lecturer zone"
                         : "Check-in completed";
    appendHistory(request.requestedAt,
                  overflow ? "CHECK_IN_OVERFLOW" : "CHECK_IN",
                  request.cardId,
                  request.plate,
                  {},
                  route.destinationSlotId);
    return result;
}

CheckInResult ParkingSystem::enqueueRequest(const VehicleRequest& request) {
    ds::LinkedQueue<VehicleRequest>& queue = waitingQueue(request.role, request.vehicleType);
    queue.enqueue(request);

    CheckInResult result;
    result.status = CheckInStatus::Queued;
    result.queuePosition = queue.size();
    result.message = "No compatible slot is available; the vehicle entered the FIFO queue";
    appendHistory(request.requestedAt,
                  "WAITING_QUEUE",
                  request.cardId,
                  request.plate,
                  {},
                  {});
    return result;
}

CheckInResult ParkingSystem::checkIn(VehicleRequest request) {
    CheckInResult rejected;
    request.cardId = normalizeCardId(request.cardId);
    request.plate = normalizePlate(request.plate);
    request.gateId = trim(request.gateId);

    if (request.cardId.empty()) {
        rejected.message = "Card ID must not be empty";
        return rejected;
    }
    if (!isValidNormalizedPlate(request.plate)) {
        rejected.message = "A normalized license plate must contain 6-12 alphanumeric characters";
        return rejected;
    }
    if (request.vehicleType == VehicleType::Any) {
        rejected.message = "Vehicle type must be MOTORCYCLE or CAR";
        return rejected;
    }
    const ParkingNode* gate = graph_.findNode(request.gateId);
    if (gate == nullptr || gate->type != NodeType::Gate || !gate->enabled) {
        rejected.message = "The entry gate does not exist or is disabled";
        return rejected;
    }
    if (sessionsByCard_.contains(request.cardId)) {
        rejected.message = "This card ID already has an active vehicle";
        return rejected;
    }
    if (cardByPlate_.contains(request.plate)) {
        rejected.message = "This license plate is already active";
        return rejected;
    }
    if (isQueued(request.cardId, request.plate)) {
        rejected.message = "The vehicle is already queued or included in a relocation plan";
        return rejected;
    }

    request.sequence = nextSequence_++;
    if (request.role == UserRole::Student) {
        RouteResult route = routeForZone(request, Zone::Student);
        if (route.found) {
            return parkRequest(request, route, false);
        }

        // Do not use a lecturer-zone slot while a lecturer with the same vehicle type is waiting.
        if (!hasLecturerWaiting(request.vehicleType)) {
            route = routeForZone(request, Zone::Lecturer);
            if (route.found) {
                return parkRequest(request, route, true);
            }
        }
        return enqueueRequest(request);
    }

    RouteResult route = routeForZone(request, Zone::Lecturer);
    if (route.found) {
        return parkRequest(request, route, false);
    }

    // Preserve FIFO among lecturers: a later arrival cannot create a plan and bypass
    // an earlier request of the same vehicle type that is already queued.
    if (!waitingQueue(UserRole::Lecturer, request.vehicleType).empty()) {
        return enqueueRequest(request);
    }

    if (!pendingRelocation_.has_value()) {
        std::optional<RelocationPlan> plan = createRelocationPlan(request);
        if (plan.has_value()) {
            pendingRelocation_ = plan;
            CheckInResult result;
            result.status = CheckInStatus::RelocationRequired;
            result.message = "The earliest eligible student overflow vehicle must be relocated";
            result.relocation = plan;
            appendHistory(request.requestedAt,
                          "RELOCATION_PLAN_CREATED",
                          request.cardId,
                          request.plate,
                          {},
                          plan->targetSlotId);
            return result;
        }
    }
    return enqueueRequest(request);
}

std::optional<OverflowEntry> ParkingSystem::peekValidOverflow(
    VehicleType type,
    const std::string& gateId) {
    OverflowHeap& heap = overflowHeap(type);
    std::vector<OverflowEntry> unreachableEntries;
    std::optional<OverflowEntry> candidate;
    while (!heap.empty()) {
        const OverflowEntry* entry = heap.top();
        if (entry == nullptr) {
            break;
        }
        const ParkingSession* session = sessionsByCard_.find(entry->cardId);
        const ParkingNode* slot = graph_.findNode(entry->slotId);
        if (session != nullptr && slot != nullptr && session->status == SessionStatus::Parked &&
            session->overflow && session->vehicleType == type &&
            session->slotId == entry->slotId && slot->zone == Zone::Lecturer &&
            slot->occupiedCardId == entry->cardId) {
            if (graph_.shortestPathToNode(gateId, entry->slotId).found) {
                // Do not pop the selected candidate. If the plan is canceled, the entry remains
                // in the heap; after a successful relocation, it becomes stale automatically.
                candidate = *entry;
                break;
            }

            // The root is valid but belongs to another component. Remove it temporarily,
            // inspect the next candidate in heap order, and reinsert it before returning.
            std::optional<OverflowEntry> unreachable = heap.pop();
            if (unreachable.has_value()) {
                unreachableEntries.push_back(std::move(*unreachable));
            }
            continue;
        }
        (void)heap.pop();  // Discard only stale entries left by check-out or relocation.
    }
    for (OverflowEntry& entry : unreachableEntries) {
        heap.push(std::move(entry));
    }
    return candidate;
}

void ParkingSystem::buildBlockerOrders(const ParkingNode& targetSlot,
                                       std::vector<BlockerMove>& removalOrder,
                                       std::vector<BlockerMove>& restoreOrder) const {
    removalOrder.clear();
    restoreOrder.clear();
    if (!targetSlot.laneId.empty()) {
        for (const ParkingNode& node : graph_.nodes()) {
            if (node.type != NodeType::Slot || node.occupiedCardId.empty() ||
                node.laneId != targetSlot.laneId ||
                node.depthFromExit >= targetSlot.depthFromExit) {
                continue;
            }
            const ParkingSession* blocker = sessionsByCard_.find(node.occupiedCardId);
            removalOrder.push_back(BlockerMove{node.occupiedCardId,
                                               blocker == nullptr ? std::string{}
                                                                  : blocker->plate,
                                               node.id,
                                               node.depthFromExit});
        }
    }
    ds::mergeSort(removalOrder, [](const BlockerMove& left, const BlockerMove& right) {
        if (left.depthFromExit != right.depthFromExit) {
            return left.depthFromExit < right.depthFromExit;
        }
        return left.slotId < right.slotId;
    });

    // Blocking vehicles are removed from nearest to farthest and pushed onto the stack.
    // After the target leaves, popping restores the correct farthest-to-nearest order.
    ds::LinkedStack<BlockerMove> temporaryStack;
    for (const BlockerMove& blocker : removalOrder) {
        temporaryStack.push(blocker);
    }
    while (!temporaryStack.empty()) {
        std::optional<BlockerMove> blocker = temporaryStack.pop();
        if (blocker.has_value()) {
            restoreOrder.push_back(std::move(*blocker));
        }
    }
}

std::optional<RelocationPlan> ParkingSystem::createRelocationPlan(
    const VehicleRequest& lecturer) {
    const std::optional<OverflowEntry> candidate =
        peekValidOverflow(lecturer.vehicleType, lecturer.gateId);
    if (!candidate.has_value()) {
        return std::nullopt;
    }

    const ParkingSession* targetSession = sessionsByCard_.find(candidate->cardId);
    const ParkingNode* targetSlot = graph_.findNode(candidate->slotId);
    if (targetSession == nullptr || targetSlot == nullptr) {
        return std::nullopt;
    }

    std::vector<BlockerMove> blockers;
    std::vector<BlockerMove> restoreOrder;
    buildBlockerOrders(*targetSlot, blockers, restoreOrder);

    std::ostringstream planId;
    planId << "MOVE-" << std::setw(4) << std::setfill('0') << nextPlanId_++;
    return RelocationPlan{planId.str(),
                          lecturer,
                          candidate->cardId,
                          targetSession->plate,
                          candidate->slotId,
                          std::move(blockers),
                          std::move(restoreOrder)};
}

RelocationResult ParkingSystem::confirmRelocation(const std::string& planId,
                                                  Timestamp confirmedAt) {
    RelocationResult result;
    if (!pendingRelocation_.has_value() ||
        toUpperAscii(trim(planId)) != toUpperAscii(pendingRelocation_->planId)) {
        result.message = "No pending relocation plan was found";
        return result;
    }

    const RelocationPlan plan = *pendingRelocation_;
    const VehicleRequest lecturer = plan.lecturerRequest;
    if (confirmedAt < lecturer.requestedAt) {
        result.message = "Confirmation time cannot precede the lecturer's arrival";
        return result;
    }
    if (sessionsByCard_.contains(lecturer.cardId) || cardByPlate_.contains(lecturer.plate)) {
        result.message = "The lecturer's card ID or license plate is already active";
        return result;
    }

    // Another lecturer slot may become free while the user reviews the plan.
    // Assign it directly and avoid an unnecessary student relocation.
    VehicleRequest admittedLecturer = lecturer;
    admittedLecturer.requestedAt = confirmedAt;
    const RouteResult freeRoute = routeForZone(admittedLecturer, Zone::Lecturer);
    if (freeRoute.found) {
        const CheckInResult parked = parkRequest(admittedLecturer, freeRoute, false);
        if (parked.status == CheckInStatus::Parked) {
            pendingRelocation_.reset();
            appendHistory(confirmedAt,
                          "RELOCATION_CANCELLED_FREE_SLOT",
                          admittedLecturer.cardId,
                          admittedLecturer.plate,
                          {},
                          parked.slotId);
            result.success = true;
            result.message = "A lecturer slot became available; assigned directly without relocating a student";
            result.lecturerCardId = admittedLecturer.cardId;
            result.lecturerSlotId = parked.slotId;
            result.lecturerRoute = parked.route;
            return result;
        }
    }

    const auto rebuildPlanOrQueue = [&](const std::string& reason) {
        pendingRelocation_.reset();
        std::optional<RelocationPlan> replacement = createRelocationPlan(lecturer);
        if (replacement.has_value()) {
            pendingRelocation_ = replacement;
            appendHistory(confirmedAt,
                          "RELOCATION_PLAN_REFRESHED",
                          lecturer.cardId,
                          lecturer.plate,
                          {},
                          replacement->targetSlotId);
            result.message = reason + "; the plan was refreshed and requires review and confirmation";
            result.temporaryRemovalOrder = replacement->temporaryRemovalOrder;
            result.restoreOrder = replacement->restoreOrder;
        } else {
            (void)enqueueRequest(lecturer);
            result.message = reason + "; the lecturer request entered the queue";
        }
    };

    ParkingSession* target = sessionsByCard_.find(plan.targetStudentCardId);
    ParkingNode* slot = graph_.findNode(plan.targetSlotId);
    if (target == nullptr || slot == nullptr || target->status != SessionStatus::Parked ||
        !target->overflow || target->slotId != plan.targetSlotId ||
        slot->occupiedCardId != target->cardId) {
        // Preserve the lecturer request: try the next reachable candidate before queueing it.
        rebuildPlanOrQueue("The target vehicle changed");
        return result;
    }

    RouteResult route = graph_.shortestPathToNode(lecturer.gateId, plan.targetSlotId);
    if (!route.found) {
        rebuildPlanOrQueue("The route to the target vehicle is no longer valid");
        return result;
    }

    std::vector<BlockerMove> currentRemovalOrder;
    std::vector<BlockerMove> currentRestoreOrder;
    buildBlockerOrders(*slot, currentRemovalOrder, currentRestoreOrder);
    const auto sameOrder = [](const std::vector<BlockerMove>& left,
                              const std::vector<BlockerMove>& right) {
        if (left.size() != right.size()) {
            return false;
        }
        for (std::size_t index = 0; index < left.size(); ++index) {
            if (left[index].cardId != right[index].cardId ||
                left[index].plate != right[index].plate ||
                left[index].slotId != right[index].slotId ||
                left[index].depthFromExit != right[index].depthFromExit) {
                return false;
            }
        }
        return true;
    };
    if (!sameOrder(currentRemovalOrder, plan.temporaryRemovalOrder) ||
        !sameOrder(currentRestoreOrder, plan.restoreOrder)) {
        pendingRelocation_->temporaryRemovalOrder = currentRemovalOrder;
        pendingRelocation_->restoreOrder = currentRestoreOrder;
        result.message = "The blocking-vehicle list changed; review and confirm the refreshed plan";
        result.temporaryRemovalOrder = std::move(currentRemovalOrder);
        result.restoreOrder = std::move(currentRestoreOrder);
        return result;
    }

    const ParkingSession originalTarget = *target;
    ParkingSession lecturerSession;
    lecturerSession.cardId = lecturer.cardId;
    lecturerSession.plate = lecturer.plate;
    lecturerSession.role = lecturer.role;
    lecturerSession.vehicleType = lecturer.vehicleType;
    lecturerSession.gateId = lecturer.gateId;
    lecturerSession.entryTime = confirmedAt;  // Exclude confirmation wait time from the fee.
    lecturerSession.slotId = plan.targetSlotId;
    lecturerSession.status = SessionStatus::Parked;
    lecturerSession.overflow = false;
    lecturerSession.sequence = lecturer.sequence;

    // Reserve all audit-log allocations before beginning the transaction.
    static_assert(std::is_nothrow_move_constructible<HistoryEntry>::value,
                  "HistoryEntry move must be noexcept for a safe audit commit");
    HistoryEntry movedHistory{nextHistoryId_,
                              confirmedAt,
                              "STUDENT_MOVED_TO_HOLDING",
                              originalTarget.cardId,
                              originalTarget.plate,
                              plan.targetSlotId,
                              "HOLDING_AREA",
                              0};
    HistoryEntry lecturerHistory{nextHistoryId_ + 1,
                                 confirmedAt,
                                 "LECTURER_CHECK_IN_AFTER_RELOCATION",
                                 lecturer.cardId,
                                 lecturer.plate,
                                 {},
                                 plan.targetSlotId,
                                 0};
    history_.reserve(history_.size() + 2);

    if (!graph_.releaseSlot(plan.targetSlotId, target->cardId)) {
        result.message = "The student's parking slot could not be released";
        return result;
    }
    std::string savedTargetSlot;
    savedTargetSlot.swap(target->slotId);
    target->status = SessionStatus::Holding;
    target->overflow = false;

    bool occupiedByLecturer = false;
    bool insertedSession = false;
    bool insertedPlate = false;
    bool transactionReady = false;
    try {
        occupiedByLecturer = graph_.occupySlot(plan.targetSlotId, lecturer.cardId);
        if (occupiedByLecturer) {
            insertedSession = sessionsByCard_.insert(lecturer.cardId, lecturerSession);
        }
        if (insertedSession) {
            insertedPlate = cardByPlate_.insert(lecturer.plate, lecturer.cardId);
        }
        if (insertedPlate) {
            // enqueue provides the strong guarantee: the node is linked only after allocation succeeds.
            holdingQueue(originalTarget.vehicleType).enqueue(originalTarget.cardId);
            transactionReady = true;
        }
    } catch (...) {
        transactionReady = false;
    }

    if (!transactionReady) {
        if (insertedPlate) {
            cardByPlate_.erase(lecturer.plate);
        }
        if (insertedSession) {
            sessionsByCard_.erase(lecturer.cardId);
        }
        if (occupiedByLecturer) {
            graph_.releaseSlot(plan.targetSlotId, lecturer.cardId);
        }
        target->status = originalTarget.status;
        target->overflow = originalTarget.overflow;
        target->slotId.swap(savedTargetSlot);
        const bool restored = graph_.occupySlot(plan.targetSlotId, originalTarget.cardId);
        result.message = restored
                             ? "Transaction failed; the relocation was fully rolled back"
                             : "CRITICAL ERROR: parking-slot rollback failed";
        return result;
    }

    // Only noexcept operations remain: the transaction has committed completely.
    pendingRelocation_.reset();
    history_.push_back(std::move(movedHistory));
    history_.push_back(std::move(lecturerHistory));
    nextHistoryId_ += 2;

    result.success = true;
    result.message = "Relocated the student vehicle and assigned the slot to the lecturer";
    result.movedStudentCardId = originalTarget.cardId;
    result.lecturerCardId = lecturer.cardId;
    result.lecturerSlotId = plan.targetSlotId;
    result.lecturerRoute = std::move(route);
    result.temporaryRemovalOrder = std::move(currentRemovalOrder);
    result.restoreOrder = std::move(currentRestoreOrder);
    return result;
}

bool ParkingSystem::rehomeHolding(VehicleType type,
                                  Timestamp eventTime,
                                  std::vector<AdmissionNotice>& admissions) {
    ds::LinkedQueue<std::string>& queue = holdingQueue(type);
    const std::size_t attempts = queue.size();
    for (std::size_t index = 0; index < attempts; ++index) {
        const std::optional<std::string> cardOptional = queue.dequeue();
        if (!cardOptional.has_value()) {
            return false;
        }
        ParkingSession* session = sessionsByCard_.find(*cardOptional);
        if (session == nullptr || session->status != SessionStatus::Holding ||
            session->vehicleType != type) {
            continue;  // Discard a stale holding node after check-out or rollback.
        }

        VehicleRequest request{session->cardId,
                               session->plate,
                               session->role,
                               session->vehicleType,
                               session->gateId,
                               eventTime,
                               session->sequence};
        RouteResult route = routeForZone(request, Zone::Student);
        if (!route.found) {
            queue.enqueue(session->cardId);
            return false;  // Preserve strict FIFO in the holding queue.
        }
        if (!graph_.occupySlot(route.destinationSlotId, session->cardId)) {
            queue.enqueue(session->cardId);
            return false;
        }

        session->slotId = route.destinationSlotId;
        session->status = SessionStatus::Parked;
        session->overflow = false;
        admissions.push_back(AdmissionNotice{session->cardId,
                                             session->plate,
                                             session->slotId,
                                             true,
                                             false,
                                             route});
        appendHistory(eventTime,
                      "HOLDING_TO_STUDENT_SLOT",
                      session->cardId,
                      session->plate,
                      "HOLDING_AREA",
                      session->slotId);
        return true;
    }
    return false;
}

void ParkingSystem::removeFromHoldingQueue(VehicleType type,
                                           const std::string& cardId) {
    (void)holdingQueue(type).removeFirst(
        [&](const std::string& queuedCard) { return queuedCard == cardId; });
}

bool ParkingSystem::admitWaiting(UserRole role,
                                 VehicleType type,
                                 Zone destinationZone,
                                 Timestamp eventTime,
                                 std::vector<AdmissionNotice>& admissions) {
    ds::LinkedQueue<VehicleRequest>& queue = waitingQueue(role, type);
    const std::size_t attempts = queue.size();
    for (std::size_t index = 0; index < attempts; ++index) {
        std::optional<VehicleRequest> requestOptional = queue.dequeue();
        if (!requestOptional.has_value()) {
            return false;
        }
        VehicleRequest request = std::move(*requestOptional);
        if (sessionsByCard_.contains(request.cardId) || cardByPlate_.contains(request.plate)) {
            continue;  // Safely discard a stale queue record.
        }

        request.requestedAt = eventTime;  // Exclude time spent waiting outside the gate from the fee.
        RouteResult route = routeForZone(request, destinationZone);
        if (!route.found) {
            queue.enqueue(std::move(request));
            return false;  // Do not allow a later vehicle to bypass the FIFO head.
        }
        const bool overflow = role == UserRole::Student && destinationZone == Zone::Lecturer;
        CheckInResult parked = parkRequest(request, route, overflow);
        if (parked.status != CheckInStatus::Parked) {
            queue.enqueue(std::move(request));
            return false;
        }
        admissions.push_back(AdmissionNotice{request.cardId,
                                             request.plate,
                                             parked.slotId,
                                             false,
                                             overflow,
                                             parked.route});
        return true;
    }
    return false;
}

void ParkingSystem::processReleasedCapacity(Zone zone,
                                            VehicleType type,
                                            Timestamp eventTime,
                                            std::vector<AdmissionNotice>& admissions) {
    if (zone == Zone::Student) {
        if (rehomeHolding(type, eventTime, admissions)) {
            return;
        }
        admitWaiting(UserRole::Student, type, Zone::Student, eventTime, admissions);
        return;
    }

    if (zone == Zone::Lecturer) {
        // A pending relocation request predates vehicles later in the queue, so it has
        // highest priority when any compatible lecturer slot becomes available.
        if (pendingRelocation_.has_value() &&
            pendingRelocation_->lecturerRequest.vehicleType == type) {
            VehicleRequest pendingLecturer = pendingRelocation_->lecturerRequest;
            pendingLecturer.requestedAt = eventTime;
            const RouteResult route = routeForZone(pendingLecturer, Zone::Lecturer);
            if (route.found) {
                const CheckInResult parked = parkRequest(pendingLecturer, route, false);
                if (parked.status == CheckInStatus::Parked) {
                    pendingRelocation_.reset();
                    admissions.push_back(AdmissionNotice{pendingLecturer.cardId,
                                                         pendingLecturer.plate,
                                                         parked.slotId,
                                                         false,
                                                         false,
                                                         parked.route});
                    appendHistory(eventTime,
                                  "RELOCATION_CANCELLED_FREE_SLOT",
                                  pendingLecturer.cardId,
                                  pendingLecturer.plate,
                                  {},
                                  parked.slotId);
                    return;
                }
            }
        }

        if (admitWaiting(UserRole::Lecturer, type, Zone::Lecturer, eventTime, admissions)) {
            return;
        }
        if (!hasLecturerWaiting(type)) {
            admitWaiting(UserRole::Student, type, Zone::Lecturer, eventTime, admissions);
        }
    }
}

CheckOutResult ParkingSystem::checkOut(const std::string& rawCardId, Timestamp exitTime) {
    CheckOutResult result;
    const std::string cardId = normalizeCardId(rawCardId);
    ParkingSession* stored = sessionsByCard_.find(cardId);
    if (stored == nullptr) {
        result.message = "No active card ID was found";
        return result;
    }

    ParkingSession session = *stored;
    try {
        result.parkedMinutes = feeCalculator_.parkedMinutes(session.entryTime, exitTime);
        result.fee = feeCalculator_.calculate(session.vehicleType, session.entryTime, exitTime);
    } catch (const std::exception& error) {
        result.message = error.what();
        return result;
    }

    Zone releasedZone = Zone::None;
    VehicleType releasedType = session.vehicleType;
    if (session.status == SessionStatus::Parked) {
        const ParkingNode* slot = graph_.findNode(session.slotId);
        if (slot == nullptr || slot->occupiedCardId != session.cardId) {
            result.message = "Inconsistent state: the session does not match the parking slot";
            return result;
        }
        releasedZone = slot->zone;
        releasedType = slot->acceptedVehicle == VehicleType::Any
                           ? session.vehicleType
                           : slot->acceptedVehicle;
        if (!graph_.releaseSlot(session.slotId, session.cardId)) {
            result.message = "The parking slot could not be released";
            return result;
        }
        result.releasedSlotId = session.slotId;
    } else if (session.status == SessionStatus::Holding) {
        // Do not leave an orphaned node in the holding queue after a vehicle exits.
        removeFromHoldingQueue(session.vehicleType, session.cardId);
    }

    cardByPlate_.erase(session.plate);
    sessionsByCard_.erase(session.cardId);
    appendHistory(exitTime,
                  "CHECK_OUT",
                  session.cardId,
                  session.plate,
                  session.slotId,
                  {},
                  result.fee);

    if (releasedZone != Zone::None) {
        processReleasedCapacity(
            releasedZone, releasedType, exitTime, result.automaticAdmissions);
    }

    result.success = true;
    result.message = "Check-out completed";
    return result;
}

std::vector<PlateMatch> ParkingSystem::fuzzySearch(const std::string& query,
                                                   std::size_t limit) const {
    return FuzzySearch::topMatches(query, activeSessions(), limit);
}

std::vector<ParkingSession> ParkingSystem::activeSessions() const {
    std::vector<ParkingSession> sessions;
    sessions.reserve(sessionsByCard_.size());
    sessionsByCard_.forEach([&](const std::string&, const ParkingSession& session) {
        sessions.push_back(session);
    });
    ds::mergeSort(sessions, [](const ParkingSession& left, const ParkingSession& right) {
        return left.cardId < right.cardId;
    });
    return sessions;
}

std::optional<ParkingSession> ParkingSystem::findSession(const std::string& cardId) const {
    const ParkingSession* session = sessionsByCard_.find(normalizeCardId(cardId));
    return session == nullptr ? std::nullopt : std::optional<ParkingSession>(*session);
}

std::vector<HistoryEntry> ParkingSystem::historySortedByTime() const {
    std::vector<HistoryEntry> output = history_;
    ds::mergeSort(output, [](const HistoryEntry& left, const HistoryEntry& right) {
        if (left.time != right.time) {
            return left.time < right.time;
        }
        return left.id < right.id;
    });
    return output;
}

std::vector<HistoryEntry> ParkingSystem::historySortedByFeeDescending() const {
    std::vector<HistoryEntry> output = history_;
    ds::mergeSort(output, [](const HistoryEntry& left, const HistoryEntry& right) {
        if (left.fee != right.fee) {
            return left.fee > right.fee;
        }
        return left.id < right.id;
    });
    return output;
}

std::vector<HistoryEntry> ParkingSystem::historyInsertionOrder() const {
    return history_;
}

std::vector<VehicleRequest> ParkingSystem::waitingRequests(UserRole role,
                                                           VehicleType type) const {
    std::vector<VehicleRequest> requests;
    const auto& queue = waitingQueue(role, type);
    requests.reserve(queue.size());
    queue.forEach([&](const VehicleRequest& request) { requests.push_back(request); });
    return requests;
}

std::vector<std::string> ParkingSystem::holdingCards(VehicleType type) const {
    std::vector<std::string> cards;
    const auto& queue = holdingQueue(type);
    cards.reserve(queue.size());
    queue.forEach([&](const std::string& cardId) { cards.push_back(cardId); });
    return cards;
}

ParkingHashStatistics ParkingSystem::hashStatistics() const noexcept {
    return ParkingHashStatistics{
        HashIndexStatistics{sessionsByCard_.size(),
                            sessionsByCard_.bucketCount(),
                            sessionsByCard_.loadFactor()},
        HashIndexStatistics{cardByPlate_.size(),
                            cardByPlate_.bucketCount(),
                            cardByPlate_.loadFactor()}};
}

ParkingStatistics ParkingSystem::statistics() const {
    ParkingStatistics result;
    for (const ParkingNode& node : graph_.nodes()) {
        if (node.type != NodeType::Slot) {
            continue;
        }
        ++result.totalSlots;
        if (!node.occupiedCardId.empty()) {
            ++result.occupiedSlots;
        }
        if (node.zone == Zone::Student) {
            ++result.studentSlots;
        } else if (node.zone == Zone::Lecturer) {
            ++result.lecturerSlots;
        }
    }
    result.activeSessions = sessionsByCard_.size();
    sessionsByCard_.forEach([&](const std::string&, const ParkingSession& session) {
        if (session.status == SessionStatus::Holding) {
            ++result.holdingVehicles;
        }
    });
    result.waitingVehicles = waitingCount();
    return result;
}

std::size_t ParkingSystem::waitingCount() const noexcept {
    return waitingStudentMotorcycles_.size() + waitingStudentCars_.size() +
           waitingLecturerMotorcycles_.size() + waitingLecturerCars_.size();
}

std::vector<std::string> ParkingSystem::validateInvariants() const {
    std::vector<std::string> errors;
    std::size_t occupiedSlots = 0;
    std::size_t holdingSessions = 0;
    const auto slotAccepts = [](const ParkingNode& slot, VehicleType type) {
        return slot.acceptedVehicle == VehicleType::Any || slot.acceptedVehicle == type;
    };

    for (const ParkingNode& node : graph_.nodes()) {
        if (node.type != NodeType::Slot || node.occupiedCardId.empty()) {
            continue;
        }
        ++occupiedSlots;
        const ParkingSession* session = sessionsByCard_.find(node.occupiedCardId);
        if (session == nullptr) {
            errors.push_back("Slot " + node.id + " references card " + node.occupiedCardId +
                             " but no session exists");
        } else {
            if (session->status != SessionStatus::Parked || session->slotId != node.id) {
                errors.push_back("Slot " + node.id + " does not reference the matching session");
            }
            if (!node.enabled) {
                errors.push_back("An occupied slot is disabled: " + node.id);
            }
            if (!slotAccepts(node, session->vehicleType)) {
                errors.push_back("The slot does not accept the session's vehicle type: " + node.id);
            }
        }
    }

    sessionsByCard_.forEach([&](const std::string& cardId, const ParkingSession& session) {
        if (cardId != session.cardId) {
            errors.push_back("The hash key does not match the session: " + cardId);
        }
        const std::string* indexedCard = cardByPlate_.find(session.plate);
        if (indexedCard == nullptr || *indexedCard != cardId) {
            errors.push_back("The plate-to-card index is incorrect for " + cardId);
        }
        if (session.status == SessionStatus::Holding) {
            ++holdingSessions;
            if (!session.slotId.empty() || session.overflow) {
                errors.push_back("A holding vehicle still has a slot or overflow flag: " + cardId);
            }
            return;
        }

        const ParkingNode* slot = graph_.findNode(session.slotId);
        if (slot == nullptr || slot->occupiedCardId != cardId) {
            errors.push_back("Session " + cardId + " has no matching parking slot");
            return;
        }
        if (!slot->enabled || !slotAccepts(*slot, session.vehicleType)) {
            errors.push_back("The session occupies a disabled or incompatible slot: " + cardId);
        }
        if (session.role == UserRole::Lecturer && slot->zone != Zone::Lecturer) {
            errors.push_back("A lecturer was assigned to the wrong zone: " + cardId);
        }
        if (session.role == UserRole::Lecturer && session.overflow) {
            errors.push_back("A lecturer session must not carry the overflow flag: " + cardId);
        }
        if (session.role == UserRole::Student) {
            const bool shouldOverflow = slot->zone == Zone::Lecturer;
            if (session.overflow != shouldOverflow) {
                errors.push_back("The student overflow flag is inconsistent: " + cardId);
            }
        }
    });

    cardByPlate_.forEach([&](const std::string& plate, const std::string& cardId) {
        const ParkingSession* session = sessionsByCard_.find(cardId);
        if (session == nullptr || session->plate != plate) {
            errors.push_back("The card-by-plate index contains an orphaned entry: " + plate);
        }
    });

    if (sessionsByCard_.size() != cardByPlate_.size()) {
        errors.push_back("The two hash tables contain different numbers of entries");
    }
    if (sessionsByCard_.size() != occupiedSlots + holdingSessions) {
        errors.push_back("The session count does not equal occupied plus holding sessions");
    }

    std::vector<std::string> waitingCards;
    std::vector<std::string> waitingPlates;
    const auto inspectQueue = [&](const ds::LinkedQueue<VehicleRequest>& queue,
                                  UserRole expectedRole,
                                  VehicleType expectedType) {
        queue.forEach([&](const VehicleRequest& request) {
            if (request.role != expectedRole || request.vehicleType != expectedType) {
                errors.push_back("A vehicle is in a queue for the wrong role or type: " + request.cardId);
            }
            if (sessionsByCard_.contains(request.cardId) || cardByPlate_.contains(request.plate)) {
                errors.push_back("A vehicle is both queued and active: " + request.cardId);
            }
            if (std::find(waitingCards.begin(), waitingCards.end(), request.cardId) !=
                waitingCards.end()) {
                errors.push_back("Duplicate card ID in a waiting queue: " + request.cardId);
            }
            if (std::find(waitingPlates.begin(), waitingPlates.end(), request.plate) !=
                waitingPlates.end()) {
                errors.push_back("Duplicate license plate in a waiting queue: " + request.plate);
            }
            waitingCards.push_back(request.cardId);
            waitingPlates.push_back(request.plate);
        });
    };
    inspectQueue(waitingStudentMotorcycles_, UserRole::Student, VehicleType::Motorcycle);
    inspectQueue(waitingStudentCars_, UserRole::Student, VehicleType::Car);
    inspectQueue(waitingLecturerMotorcycles_, UserRole::Lecturer, VehicleType::Motorcycle);
    inspectQueue(waitingLecturerCars_, UserRole::Lecturer, VehicleType::Car);

    std::vector<std::string> holdingCards;
    const auto inspectHolding = [&](const ds::LinkedQueue<std::string>& queue,
                                    VehicleType expectedType) {
        queue.forEach([&](const std::string& cardId) {
            if (std::find(holdingCards.begin(), holdingCards.end(), cardId) !=
                holdingCards.end()) {
                errors.push_back("Duplicate card ID in the holding queue: " + cardId);
            }
            holdingCards.push_back(cardId);
            const ParkingSession* session = sessionsByCard_.find(cardId);
            if (session == nullptr || session->status != SessionStatus::Holding) {
                errors.push_back("A holding-queue node has no holding session: " + cardId);
            } else if (session->vehicleType != expectedType) {
                errors.push_back("A vehicle is in the wrong holding queue: " + cardId);
            }
        });
    };
    inspectHolding(holdingMotorcycles_, VehicleType::Motorcycle);
    inspectHolding(holdingCars_, VehicleType::Car);

    sessionsByCard_.forEach([&](const std::string& cardId, const ParkingSession& session) {
        if (session.status == SessionStatus::Holding &&
            std::count(holdingCards.begin(), holdingCards.end(), cardId) != 1) {
            errors.push_back("A holding session does not have exactly one queue node: " + cardId);
        }
    });

    if (pendingRelocation_.has_value()) {
        const RelocationPlan& plan = *pendingRelocation_;
        const VehicleRequest& request = pendingRelocation_->lecturerRequest;
        if (request.role != UserRole::Lecturer || request.vehicleType == VehicleType::Any) {
            errors.push_back("The pending plan does not contain a valid lecturer request");
        }
        if (sessionsByCard_.contains(request.cardId) || cardByPlate_.contains(request.plate)) {
            errors.push_back("The lecturer in the relocation plan already has a session");
        }
        if (std::find(waitingCards.begin(), waitingCards.end(), request.cardId) !=
                waitingCards.end() ||
            std::find(waitingPlates.begin(), waitingPlates.end(), request.plate) !=
                waitingPlates.end()) {
            errors.push_back("The pending lecturer is also present in a waiting queue");
        }
        const ParkingSession* target = sessionsByCard_.find(plan.targetStudentCardId);
        const ParkingNode* targetSlot = graph_.findNode(plan.targetSlotId);
        if (target == nullptr || targetSlot == nullptr ||
            target->status != SessionStatus::Parked || !target->overflow ||
            target->role != UserRole::Student ||
            target->vehicleType != request.vehicleType ||
            target->slotId != plan.targetSlotId ||
            targetSlot->zone != Zone::Lecturer || !targetSlot->enabled ||
            targetSlot->occupiedCardId != plan.targetStudentCardId) {
            errors.push_back("The pending plan's target vehicle is no longer valid");
        }
    }
    return errors;
}

void ParkingSystem::appendHistory(Timestamp time,
                                  std::string event,
                                  const std::string& cardId,
                                  const std::string& plate,
                                  std::string fromSlot,
                                  std::string toSlot,
                                  Money fee) {
    history_.push_back(HistoryEntry{nextHistoryId_++,
                                    time,
                                    std::move(event),
                                    cardId,
                                    plate,
                                    std::move(fromSlot),
                                    std::move(toSlot),
                                    fee});
}

}  // namespace parking
