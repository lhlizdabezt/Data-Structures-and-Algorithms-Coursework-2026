# 1. System Analysis and Design

## 1.1. Objectives

The system must solve three groups of problems at the same time:

1. **Dynamic data management:** vehicles enter and leave continuously, requiring
   fast lookup by card ID and license plate while keeping parking-space state
   consistent.
2. **Route optimization:** path lengths vary across the map, so the system must
   find the nearest available space by total distance rather than by edge count.
3. **Overload handling and imperfect data:** vehicles must wait when the parking
   facility is full, cameras may misread license plates, and Students may
   overflow into the Lecturer zone.

The technical objective is to demonstrate data structures and algorithms
clearly, rather than build only a CRUD application.

## 1.2. Functional scope

- Read the map and camera logs from files.
- Check vehicles in, reject duplicate card IDs and license plates, assign
  parking spaces, and print routes.
- Check vehicles out, calculate fees automatically, release spaces, and admit
  waiting vehicles.
- Manage a FIFO Queue when no space is available.
- Return up to three active vehicles closest to a Fuzzy Search query.
- Separate Student and Lecturer zones and allow conditional overflow parking.
- Use a Priority Queue to select the earliest Student overflow vehicle.
- Use a Stack to define the order for removing and restoring blocking vehicles.
- Sort history with Merge Sort and validate invariants after each mutation.

## 1.3. Architecture

```mermaid
flowchart LR
    UI["Console UI / Demo"] --> PS["ParkingSystem"]
    Loader["DataLoader CSV"] --> Graph["ParkingGraph"]
    Loader --> PS
    PS --> Graph
    PS --> CardHash["HashTable: card to session"]
    PS --> PlateHash["HashTable: plate to card"]
    PS --> Queues["LinkedQueue: waiting and holding"]
    PS --> Heap["BinaryMinHeap: overflow"]
    PS --> Fee["FeeCalculator"]
    PS --> Fuzzy["FuzzySearch + Levenshtein"]
    Graph --> Dijkstra["Dijkstra + BinaryMinHeap"]
    Graph --> BFS["BFS + LinkedQueue"]
    Heap --> Plan["RelocationPlan"]
    Plan --> Stack["LinkedStack: blocker restoration"]
```

`ParkingSystem` is the only class that coordinates state changes. This design
prevents the UI from updating a Hash Table without updating the corresponding
parking space, or vice versa.

## 1.4. Primary data model

### `ParkingNode`

- `id`, `label`: identifier and display name.
- `type`: gate, junction, or parking space.
- `zone`: Student or Lecturer.
- `acceptedVehicle`: motorcycle or car.
- `laneId`, `depthFromExit`: position in a narrow lane.
- `occupiedCardId`: reverse link from the space to its session.

### `ParkingSession`

- Normalized card ID and license plate.
- Role, vehicle type, entry gate, and entry time.
- Current parking space or `Holding` state.
- `overflow` flag and sequence value for tie-breaking.

### `VehicleRequest`

A check-in or Queue request containing vehicle information, entry gate, request
time, and arrival sequence.

### `RelocationPlan`

- The target Student vehicle selected by the Min-Heap: the earliest vehicle
  reachable from the Lecturer's gate.
- The parking space to reclaim.
- The order for removing blocking vehicles.
- The restoration order produced by popping the Stack.
- The Lecturer check-in request awaiting confirmation. It retains its arrival
  order and is not yet a billable parking session.

## 1.5. Rationale for data-structure selection

### Hash Table — parking-session lookup

The system uses two separate-chaining hash tables:

- `cardId -> ParkingSession` for average `O(1)` check-out lookup.
- `normalizedPlate -> cardId` to prevent the same plate from checking in twice.

Separate chaining uses a singly linked list, matching the course lectures.
Deletion requires no tombstone, and the table rehashes when its load factor
exceeds `0.75`.

### Linked Queue — waiting vehicles

A Queue directly represents FIFO order. Four independent queues are used:

- Student motorcycles and Student cars.
- Lecturer motorcycles and Lecturer cars.

Separating vehicle types prevents a car at the front of a queue from blocking
an available motorcycle space. `front` and `rear` make both enqueue and
dequeue `O(1)`.

### Binary Min-Heap — Dijkstra and overflow parking

One custom heap template is reused:

- Dijkstra prioritizes `(distance, nodeId)`.
- Overflow parking prioritizes `(entryTime, sequence, cardId)`.

No decrease-key operation is required. When a shorter distance is found, the
system pushes a new state; when a state is popped, stale records are discarded.
The overflow Heap also uses lazy deletion after check-out.
`peekValidOverflow(type, gateId)` scans the Heap in priority order when it
creates a relocation plan:

1. Stale entries caused by check-out or relocation are removed permanently.
2. Valid entries unreachable from `gateId` are popped into a temporary buffer.
3. The first valid, reachable entry is selected but not popped.
4. Every buffered entry is pushed back before the function returns.

This process selects the earliest overflow vehicle **within the reachable set**
on a map with multiple gates or disconnected components. It also preserves
candidates in other components and candidates whose plans are later canceled.

### Stack — relocation in a narrow lane

Assume the target vehicle is at depth 3 and blocking vehicles are at depths 1
and 2:

1. Remove the vehicle at depth 1 and push it onto the Stack.
2. Remove the vehicle at depth 2 and push it onto the Stack.
3. Remove the target vehicle.
4. Pop the depth-2 vehicle, then the depth-1 vehicle, to restore the original
   order.

The Stack therefore serves a real business purpose; it is not included merely
to satisfy a checklist.

### Graph adjacency list

The parking map is sparse, so an adjacency list uses `O(V+E)` memory, compared
with `O(V²)` for an adjacency matrix. Parking-space nodes hold dynamic state,
while edges hold distances in meters.

## 1.6. Algorithms

### Dijkstra to the nearest available space

1. Set `distance[start] = 0` and all other distances to infinity.
2. Push the start node into the Min-Heap.
3. Pop the node with the smallest distance.
4. Relax every valid edge with a positive weight.
5. After processing, scan compatible available spaces in the required zone and
   select the one with the smallest distance.
6. On a tie, select the lexicographically smaller space ID.
7. Reconstruct the route with the `parent` array.

The sample graph shows that BFS selects a direct 20 m edge because it has one
edge, while Dijkstra selects a three-edge route totaling 10 m.

### Selecting a reachable overflow vehicle

The Heap establishes global order by `(entryTime, sequence, cardId)`, but that
order does not guarantee that a given gate can reach the first entry's parking
space. The system checks routes with Dijkstra in Heap order, temporarily skips
entries in other components, and selects the first reachable entry. It then
reinserts the skipped entries, preserving global priority for requests from
other gates.

### Levenshtein Distance

Before matching, license plates are converted to uppercase and spaces, `-`, and
`.` are removed. The recurrence is:

```text
dp[i][j] = min(
    dp[i-1][j] + 1,      // deletion
    dp[i][j-1] + 1,      // insertion
    dp[i-1][j-1] + cost  // match or replacement
)
```

The implementation retains only two rows, so its memory complexity is
`O(min(m,n))`. All active vehicles are scored, sorted with Merge Sort by
`(distance, plate, cardId)`, and limited to the top three results.

### Merge Sort

Merge Sort orders fuzzy-search results and history records. It is stable,
always runs in `O(n log n)`, and directly follows the Merge Sort material in
the course lectures.

## 1.7. Business workflows

### Check-in

```mermaid
flowchart TD
    A["Normalize and validate data"] --> B{"Duplicate card, plate, or Queue request?"}
    B -- Yes --> R["Reject"]
    B -- No --> C{"Role"}
    C -- Student --> D["Dijkstra in Student zone"]
    D -- Space available --> P["Write Hash indexes + occupy space"]
    D -- Full --> E{"Compatible Lecturer waiting?"}
    E -- No --> F["Dijkstra in Lecturer zone"]
    F -- Space available --> O["Overflow parking + push Overflow Heap"]
    F -- Full --> Q["Enqueue FIFO"]
    E -- Yes --> Q
    C -- Lecturer --> G["Dijkstra in Lecturer zone"]
    G -- Space available --> P
    G -- Full --> W{"Existing pending plan or same-type Lecturer Queue?"}
    W -- Yes --> Q
    W -- No --> H{"Valid, reachable Student overflow vehicle?"}
    H -- Yes --> M["Create RelocationPlan"]
    H -- No --> Q
```

`pendingRelocation` is a Lecturer request that arrived before requests
enqueued later. While its plan is pending, it also prevents Students from
taking a compatible space in the Lecturer zone.

### Check-out

1. Find the card ID in the Hash Table.
2. Verify that the exit time is not earlier than the entry time.
3. Calculate the billable started hours and the fee for the vehicle type.
4. Release the space if the session is `Parked`.
5. Remove the corresponding entries from both Hash Tables in sync.
6. Record the history event.
7. If a Student space becomes available, prioritize `Holding`, then the
   Student Queue.
8. If a Lecturer space becomes available, prioritize the Lecturer request in a
   pending relocation plan, then the Lecturer Queue. Admit a Student overflow
   vehicle only when no compatible Lecturer demand remains.

### Two-stage relocation

- Stage 1, `createRelocationPlan`: create an alert only; do not move a vehicle
  without confirmation.
- Stage 2, `confirmRelocation`: after confirmation, move the Student vehicle to
  `Holding`, assign its previous space to the Lecturer, and record two history
  events.
- The Lecturer's `entryTime` is the confirmation and assignment time, so time
  spent reviewing and awaiting confirmation is not billed.
- If a compatible Lecturer space becomes available before confirmation, the
  pending request receives it before later Queue entries, and the plan is
  canceled. Because the selected candidate was not popped, the target overflow
  vehicle remains in the Heap for the next plan.
- If the space-assignment or Hash transaction fails, the Student vehicle and
  parking-space state are rolled back.

## 1.8. Invariants

After each sequence of mutations, `validateInvariants()` verifies:

1. Each card ID and license plate has at most one session. The two Hash Tables
   have equal sizes and consistent reverse links.
2. Each occupied space has exactly one `Parked` session, and each `Parked`
   session has exactly one space whose reverse link contains the same card ID.
3. Every occupied space is `enabled` and accepts the session's vehicle type.
4. A `Holding` session has no space, has no overflow flag, and appears exactly
   once in the holding Queue for its vehicle type.
5. Every node in a holding Queue refers to a valid `Holding` session, and no
   holding card ID is duplicated.
6. A Student in the Lecturer zone must have `overflow=true`; a Student in the
   Student zone must not have this flag.
7. A Lecturer is always in the Lecturer zone and never has the overflow flag.
8. Each waiting Queue contains only its designated role and vehicle type, has
   no duplicate card IDs or plates, and contains no vehicle with an active
   session.
9. A request in a pending plan must be a Lecturer with a specific vehicle type,
   must have no session, and must not also be in a Queue.
10. A pending plan's target must remain a `Parked` Student overflow vehicle in
    an enabled Lecturer space, must have the same vehicle type as the request,
    and must match the space's reverse link.
11. `activeSessions = occupiedSlots + holdingSessions`.

## 1.9. Complexity

| Operation | Time | Auxiliary memory |
|---|---:|---:|
| Hash find/insert/erase | Average `O(1)`, worst `O(n)` | `O(n+b)` |
| Queue enqueue/dequeue | `O(1)` | `O(n)` total |
| Stack push/pop | `O(1)` | `O(b)` blocking vehicles |
| Heap push/pop | `O(log n)` | `O(n)` |
| BFS | `O(V+E)` | `O(V)` |
| Dijkstra + lazy Min-Heap | `O((V+E) log E)` | `O(V+E)` |
| Levenshtein for one pair | `O(mn)` | `O(min(m,n))` |
| Fuzzy Search across `N` vehicles | `O(Nmn + N log N)` | `O(N + min(m,n))` |
| Merge Sort | `O(n log n)` | `O(n)` |
| Select earliest reachable overflow vehicle | Worst case `O(o(V+E) log E + o log o)` | `O(V+E+o)` |
| Plan a lane with `b` blocking vehicles | `O(S + b log b)` | `O(b)` |

`S` is the number of spaces scanned to identify vehicles in the same lane.
`o` is the number of current entries in the Overflow Heap, including stale
entries not yet removed. If the entry at the top of the Heap is reachable,
overflow selection runs Dijkstra only once. The worst case occurs when up to
`o` entries in other components must be checked, popped, and pushed back.
Dijkstra has no decrease-key operation, so a vertex may be pushed again after
each successful relaxation. The Heap can therefore hold `O(E)` entries, and
each push or pop costs `O(log E)`, yielding `O((V+E) log E)`.

## 1.10. Assumptions and limitations

- The current fee formula is a sample configuration and must be changed if the
  official assignment specifies different rates.
- The Graph supports multiple gates and disconnected components; relocation
  selects only a target reachable from the request's actual gate. The system
  still simulates one process and does not handle concurrent check-in requests.
- In the worst case, many overflow entries may be in unreachable components,
  causing `peekValidOverflow` to run Dijkstra for each candidate. Large data
  sets could be optimized with one Dijkstra run or cached reachability per gate.
- Runtime state is not persisted across launches. The assignment requires only
  the map and camera-log files. A snapshot can be added if the rubric requires
  persistence.
- Fuzzy Search uses standard Levenshtein Distance. It does not assign custom
  weights to OCR-confusable pairs such as `0/O` and `5/S`, keeping the
  algorithm easy to explain and verify.
