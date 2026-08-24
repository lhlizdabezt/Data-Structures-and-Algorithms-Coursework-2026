# 2. Requirements-to-Code-to-Test Traceability Matrix

This matrix shows that every requirement in Project 11 has an implementation
and corresponding execution evidence, preventing features from existing only
in the report. Test names in backticks are preserved exactly as printed by the
test runner.

| ID | Requirement/criterion | Data structure/algorithm | Primary code location | Test/demo evidence |
|---|---|---|---|---|
| R01 | Read the map from a file | CSV parser, transactional load | `DataLoader.cpp` | `DataLoader: invalid edge file preserves the previous graph` |
| R02 | Read noisy camera logs | CSV parser + normalization | `DataLoader.cpp`, `Types.cpp` | `DataLoader: quoted CSV fields and camera logs` |
| R03 | Map card ID to parking session | Chained Hash Table | `HashTable.hpp`, `ParkingSystem.cpp` | `HashTable: collision, erase, and rehash` |
| R04 | Reject duplicate license plates | Hash Table `plate -> card` | `ParkingSystem::checkIn` | `Check-in/check-out and duplicate rejection` |
| R05 | Check in and record the entry time | Hash + Graph | `ParkingSystem::checkIn` | Demo step 2 |
| R06 | Check out and release the space | Hash erase + Graph update | `ParkingSystem::checkOut` | `Check-in/check-out and duplicate rejection` |
| R07 | Calculate fees automatically | Per-started-hour rounding | `FeeCalculator.cpp` | `FeeCalculator: 59-, 60-, and 61-minute thresholds` |
| R08 | Enqueue a vehicle when the parking facility is full | FIFO Linked Queue | `LinkedQueue.hpp`, `enqueueRequest` | `Queue: three waiting vehicles are admitted in FIFO order` |
| R09 | Prevent a car from blocking a motorcycle | Queues separated by vehicle type | `ParkingSystem.hpp` | `Vehicle-type Queues prevent head-of-line blocking` |
| R10 | Model the parking facility | Adjacency-list Graph | `ParkingGraph.hpp/.cpp` | Loads 17 nodes and 34 directed arcs from the sample data |
| R11 | Find the nearest space by meters | Dijkstra + Binary Min-Heap | `ParkingGraph::runDijkstra` | `Graph: Dijkstra minimizes distance; BFS minimizes edge count` |
| R12 | Demonstrate BFS | BFS + Linked Queue | `bfsToNearestSlot` | Demo: BFS 20 m, Dijkstra 10 m |
| R13 | Use deterministic tie-breaking | Compare distance, then ID | `ParkingGraph.cpp` | `Graph: deterministic slot-ID tie-break` |
| R14 | Return the top three Fuzzy Search matches | Levenshtein + Merge Sort | `FuzzySearch.cpp` | `Fuzzy Search top-3 active vehicle` |
| R15 | Normalize license plates | Uppercase and remove separators | `Types.cpp` | `String normalization and Levenshtein distance` |
| R16 | Allow Student overflow into the Lecturer zone | Zone policy + overflow flag | `ParkingSystem::checkIn` | `Relocation: Heap selects earliest vehicle; Stack preserves order` |
| R17 | Select the earliest Student overflow vehicle reachable from the correct gate | Min-Heap; temporarily pop and reinsert entries in other components; lazy deletion | `peekValidOverflow(type, gateId)` | `GATE_B` selects and confirms `OVER_B`; a later request from `GATE_A` can still select `OVER_A` |
| R18 | Remove and restore blocking vehicles | LIFO Linked Stack | `createRelocationPlan` | Push `LM01, LM02`; pop `LM02, LM01` |
| R19 | Require confirmation before relocation and exclude confirmation wait time from billing | Two-stage transaction; `entryTime = confirmedAt` | `confirmRelocation` | Lecturer check-out 60 seconds after confirmation incurs only the minimum fee |
| R20 | Prioritize vehicles in the holding area | Holding Linked Queue | `rehomeHolding` | `Holding has priority over the waiting Queue` |
| R21 | Report historical records | Stable Merge Sort | `historySortedByTime/Fee` | `History uses MergeSort and preserves invariants after operations` |
| R22 | Maintain system-wide consistency | Invariants for Hash/space/Queue/Holding/pending state/vehicle type | `validateInvariants` | All integration tests + demo |
| R23 | Reduce memory-leak and undefined-behavior risk | RAII; sanitizers when their runtimes are available | Entire project | `NOT_PROVIDED` on the final verification toolchain |
| R24 | Handle Hash Table load | Rehash at load factor 0.75 | `HashTable::rehash` | Stress test with 10,000 keys |
| R25 | Prevent later arrivals from bypassing a pending relocation | Arrival-time priority + Heap retains its candidate | `hasLecturerWaiting`, `processReleasedCapacity` | `Pending relocation has priority and plan cancellation preserves Heap candidate` |

## Current set of 24 tests

1. HashTable collision, erase, and rehash.
2. LinkedQueue FIFO and the empty → populated → empty lifecycle.
3. LinkedStack LIFO.
4. BinaryMinHeap priority order.
5. MergeSort stability when keys are equal.
6. String normalization and Levenshtein Distance.
7. FeeCalculator at 59, 60, and 61 minutes and with negative elapsed time.
8. Quoted CSV fields and camera logs.
9. Dijkstra by distance in meters versus BFS by edge count.
10. Parking-space ID tie-breaking and rejection of negative edges.
11. Transactional loading when an edge file is invalid.
12. Check-in/check-out and duplicate card and plate rejection.
13. Three waiting vehicles served in correct FIFO order with correct queue
    positions.
14. The Heap selects between two overflow vehicles, and the Stack creates the
    correct removal and restoration orders. With two gates in disconnected
    components, it skips the
    earlier but unreachable vehicle, selects the reachable target, and then
    asserts that a request from the other component can still select the
    reinserted entry.
15. The target vehicle checks out before confirmation: the plan is canceled,
    but the Lecturer request is retained.
16. A pending relocation precedes later arrivals, and canceling the plan does
    not remove the earliest overflow candidate from the Heap.
17. A Lecturer-zone space prioritizes the Lecturer Queue over the Student Queue.
18. A vehicle in the holding area has priority over the Queue.
19. Fuzzy Search returns a complete top three with deterministic tie-breaking
    and the correct result limit.
20. Car end-to-end workflow: overflow, relocation, rehoming, and the 61-minute
    fee.
21. The car Queue does not block motorcycles.
22. History Merge Sort and invariants after a sequence of operations.
23. Invalid input, February 31, and an unreachable graph.
24. Hash Table stress test with 10,000 keys.

## Pre-submission checklist

- [x] Core data structures are implemented from scratch.
- [x] Code is separated into `.hpp/.cpp` files and does not use
  `bits/stdc++.h` or variable-length arrays.
- [x] Sample data files and line-error validation are included.
- [x] A deterministic demo runs without manual input.
- [x] Tests cover happy paths, edge cases, and integration.
- [x] The build is warning-free.
- [ ] ASan/UBSan: `NOT_PROVIDED` because the final verification toolchain
  lacks the required runtimes.
- [x] Big-O analysis maps directly to the code.
- [x] A defense scenario and challenge questions are included.
- [ ] Complete the Group 08, Student, and Instructor information.
- [ ] Check against the official rubric if the Instructor publishes one.
- [ ] Replace the fee formula if the assignment specifies different rates.
- [ ] Create DOCX/PPTX files from the university template if required.
