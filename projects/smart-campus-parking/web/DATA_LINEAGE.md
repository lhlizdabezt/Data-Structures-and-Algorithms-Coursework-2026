# Web-to-C++17 data lineage

This document separates computation from presentation. `demo.json` is an immutable evidence artifact: the website cannot write back to it and exposes no endpoint that controls `ParkingSystem`.

| Web feature | JSON field | C++ or input-data source | Web-side processing |
|---|---|---|---|
| Summary statistics | `graph.*Count`, `scenario.eventCount`, `business.finalState.statistics` | `ParkingGraph::nodeCount`, `ParkingGraph::edgeCount`, `ParkingSystem::statistics` | Format numbers |
| Weighted map | `graph.nodes`, `graph.edges` | `ParkingGraph::nodes`; `DataLoader::parseCsvLine` reads `edges.csv` and verifies the arc count | Build SVG from supplied view coordinates |
| BFS | `algorithms.routeComparison.bfs` | `ParkingGraph::bfsToNearestSlot` | Highlight `path`; display edge count and weight |
| Dijkstra | `algorithms.routeComparison.dijkstra` | `ParkingGraph::shortestPathToNearestSlot` | Highlight `path`; display edge count and weight |
| Check-in | `business.checkIns`, `CHECK_IN` event | `ParkingSystem::checkIn` | Display the request, decision, route, and snapshot |
| Check-out and fee | `business.checkOuts`, `CHECK_OUT` event | `ParkingSystem::checkOut`; `FeeCalculator` | Format `feeVnd` for the selected locale |
| Hash Table | `beforeState.hashTables`, `afterState.hashTables`, `HASH_LOOKUP` event | `ParkingSystem::hashStatistics`, `ParkingSystem::findSession` | Display entries, buckets, load factor, and session |
| Queue | `beforeState.waitingQueues`, `afterState.waitingQueues` | `ParkingSystem::waitingRequests`; data copied by `LinkedQueue::forEach` from front to rear | Place items in array order |
| Relocation Min-Heap | `RELOCATION_PLAN` event | `ParkingSystem::checkIn` and `createRelocationPlan` select a candidate through `BinaryMinHeap` | Display target and plan ID |
| Relocation Stack | `structures.relocationStack.steps` | `RelocationPlan`; the exporter uses the C++ `LinkedStack` to record each PUSH/POP and verify pop order | Move between steps with Previous / Next |
| Fuzzy search | `algorithms.fuzzySearch` | `DataLoader::loadCameraReadings`, `ParkingSystem::fuzzySearch`, C++ Levenshtein | Display rank, edit distance, and similarity |
| Merge Sort | `algorithms.mergeSort.before/after` | `ParkingSystem::historyInsertionOrder`, `historySortedByFeeDescending`, `ds::mergeSort` | Display before and after lists |
| Invariant | `verification.finalInvariant` | `ParkingSystem::validateInvariants` | Show PASS when the C++ violation list is empty |
| Unit tests | `verification.unitTests` | Receipt written by `smart_parking_tests --evidence-out` after an actual run | Display status and cases without inference |
| Sanitizer | `verification.sanitizer` | V2 receipt available only when an instrumented sanitizer test binary completes | Display the receipt or `NOT_PROVIDED` |

## Additional read-only projections

`ParkingSystem` adds four const projections: `historyInsertionOrder`, `waitingRequests`, `holdingCards`, and `hashStatistics`. They return copies or counts, never pointers, mutable references, or internal containers. All mutations still pass through `checkIn`, `checkOut`, and `confirmRelocation`.

## Export rejection conditions

The exporter exits with an error if the scenario does not create a relocation, the real Hash lookup fails, the camera log is empty, the arc count in `edges.csv` differs from the graph, the Stack trace differs from the plan, JSON writing does not complete, or the final invariant check reports a violation.
