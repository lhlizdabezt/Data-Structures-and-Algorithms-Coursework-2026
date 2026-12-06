# Project 11 — Smart Parking and Wayfinding System

**Smart Campus Parking — C++17, advanced level**

This project simulates a multi-zone motorcycle and car parking facility on a
university campus. The system manages check-in and check-out, calculates fees,
queues vehicles when the parking facility is full, finds routes to available
spaces, searches noisy camera logs for license plates, and handles student
overflow parking in the Lecturer zone.

## Defense presentation

The [editable PowerPoint deck](docs/Smart-Campus-Parking-Defense.pptx) walks through the parking workflow, data structure choices, weighted route comparison, and validation evidence across 12 slides. Open it in PowerPoint or LibreOffice Impress. The submitted slides and speaker notes are in Vietnamese.

The cover includes a resized aerial parking lot photograph by Gabriel Picard, shared under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/). The university mark identifies the course institution. [Photograph source](https://commons.wikimedia.org/wiki/File:Aerial_view_of_an_empty_car_parking_lot.jpg) · [University visual identity](https://hcmus.edu.vn/he-thong-nhan-dien-thuong-hieu/)

## Team report

The [29-page report](docs/Smart-Campus-Parking-Report.pdf) covers check-in, routing, relocation, noisy plate search, and the 24-test verification matrix. The public copy preserves the team bylines and the Vietnamese submission prose, with English labels in all eight diagrams. Institutional student IDs are withheld.

![Weighted parking graph showing a direct 20-meter link and alternative connections](docs/team-report/assets/generated/fig01_parking_topology.svg)

Rebuild the report from this directory with Typst. The source uses Times New Roman and DejaVu Sans Mono.

```bash
typst compile docs/team-report/main.typ Smart-Campus-Parking-Report.pdf
```

## Quality status

- Builds cleanly with `-Wall -Wextra -Wpedantic -Wconversion -Wshadow`.
- All 24 automated tests pass.
- A sanitizer target is available. A `PASS` result is reported only when the
  instrumented test binary produces a `SANITIZER` receipt. Without that receipt,
  the website reports `NOT_PROVIDED`.
- The automated demo validates invariants after critical business workflows.
- The project does not use `std::unordered_map`, `std::queue`, `std::stack`, or
  `std::priority_queue` as substitutes for the graded data structures.

## Features, data structures, and algorithms

| Feature | Primary implementation |
|---|---|
| Check-in/check-out | Separate-chaining Hash Tables with two indexes: `card -> session` and `plate -> card` |
| Full parking facility | Dedicated FIFO Linked Queues by role and vehicle type |
| Wayfinding | Adjacency-list Graph; Dijkstra with a Binary Min-Heap |
| Illustrative comparison | BFS with a Linked Queue to distinguish “fewest edges” from “shortest distance in meters” |
| Camera license-plate misread | String normalization + Levenshtein Distance + top-3 results |
| Student overflow parking | Min-Heap selects the earliest vehicle reachable from the Lecturer gate |
| Removing vehicles from a narrow lane | Stack stores blocking vehicles and restores them in LIFO order |
| Historical reports | Stable Merge Sort |
| Data integrity | Invariants for the bidirectional Hash indexes, parking spaces, Queue/Holding state, pending plans, and vehicle types |

All data structures under `include/ds/` are implemented from scratch in C++17.
`std::string`, `std::vector`, `std::unique_ptr`, streams, and `chrono` are used
only as language and runtime infrastructure.

## Quick start

Requirement: a C++17-compatible compiler (`clang++`, `g++`, or MSVC).

### Make (macOS/Linux)

```bash
make
make test
make demo
make sanitize
```

`make sanitize` requires a toolchain with the AddressSanitizer and
UndefinedBehaviorSanitizer runtimes. A failed command does not produce a PASS
receipt, and the website must not infer a PASS result.

Run the interactive menu:

```bash
./build/smart_parking
```

Run with a different data directory:

```bash
./build/smart_parking --data-dir /path/to/data
```

### CMake

```bash
cmake -S . -B build-cmake
cmake --build build-cmake
ctest --test-dir build-cmake --output-on-failure
./build-cmake/smart_parking --demo --data-dir data
```

Build with sanitizers through CMake:

```bash
cmake -S . -B build-san -DENABLE_SANITIZERS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build-san
ctest --test-dir build-san --output-on-failure
```

## Project structure

```text
DoAn11_SmartCampusParking/
├── app/main.cpp                  # Interactive menu and automated demo
├── data/                         # Sample map, fee, and camera-log data
├── include/
│   ├── domain/                   # Enums, models, and business results
│   ├── ds/                       # Custom data-structure implementations
│   ├── graph/ParkingGraph.hpp    # Graph, BFS, and Dijkstra
│   ├── io/DataLoader.hpp         # CSV/config parser
│   └── services/                 # Business logic, fees, and fuzzy search
├── src/                          # Module implementations
├── tests/test_main.cpp           # Test runner with no external dependencies
├── CMakeLists.txt
└── Makefile
```

## Input data

### `data/nodes.csv`

```text
id,label,type,zone,vehicle_type,lane,depth
```

- `type`: `GATE`, `JUNCTION`, or `SLOT`.
- `zone`: `NONE`, `STUDENT`, or `LECTURER`.
- `vehicle_type`: `ANY`, `MOTORCYCLE`, or `CAR`.
- `lane` and `depth` describe vehicle order in a narrow lane for Stack planning.

### `data/edges.csv`

```text
from,to,distance_m,bidirectional,enabled
```

All weights must be positive. The sample file intentionally contains a direct
20 m edge and a 10 m alternate route to demonstrate why Dijkstra is required
instead of BFS.

### `data/camera_logs.csv`

```text
timestamp,camera_id,recognized_plate
```

For example, `59-X1.123.4S` simulates a camera mistaking `5` for `S`.

### `data/fees.cfg`

Fees are charged by each started hour, rounded up, with a one-hour minimum. Time
spent outside the gate in a Queue or awaiting relocation confirmation is not
billed. A Lecturer's `entryTime` begins only when a parking space is actually
assigned.

## Established business rules

1. Students have priority in the Student zone. They may overflow into the
   Lecturer zone only when the Student zone has no compatible space and no
   Lecturer with the same vehicle type is waiting.
2. Lecturers may park only in the Lecturer zone.
3. If the Lecturer zone is full because of student overflow parking, the
   Min-Heap selects the earliest overflow student vehicle reachable from the
   Lecturer's gate. The system then creates an alert and a two-stage relocation
   plan. On a map with disconnected components, valid but unreachable entries
   are removed temporarily and then reinserted, so they are not lost from the
   Heap. The selected candidate is also not popped when a new plan is created.
4. A Lecturer request in a pending relocation plan arrived first and therefore
   has the highest priority when any compatible Lecturer space becomes
   available. The Lecturer Queue is next, followed by a Student vehicle. If the
   pending request receives a space directly, the plan is canceled, but the
   overflow candidate remains in the Heap for future scheduling.
5. After confirmation, the Student vehicle moves to the holding area while its
   parking session and entry time remain unchanged. Billing for the Lecturer
   begins when the relocation is confirmed and the space is assigned. When a
   Student space becomes available, a vehicle in the holding area has priority
   over the Queue.
6. Every tie uses a deterministic tie-break rule so the demo is reproducible.

## Project information

- Course: Data Structures and Algorithms Laboratory.
- Class: `24DTV_DKD2`.
- Instructor: M.Sc. Trần Tuấn Kiệt.
- Team: Group 08.

## Web evidence for the project defense

The canonical web interface is under `web/` and follows the pipeline
`C++17 core -> demo.json -> static visualizer`.

```bash
make web-data
python3 web/serve.py
```

`make web-data` runs the actual test binary to generate a receipt, then runs
`smart_parking --export-json web/data/demo.json`. Python serves static files
only; all algorithms and business state remain in the C++17 implementation.
Windows, macOS, and Linux instructions and project-defense answers are in
`web/README_WEB.md`.
