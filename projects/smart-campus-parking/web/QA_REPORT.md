# QA Report - Topic 11 Smart Parking Digital Twin

Current verification date: **2026-08-24**.

## Verified results

| Item | Result | Current evidence |
|---|---|---|
| Repository build | PASS | Nine C11 foundation targets, seven advanced C/C++ targets, and two C++17 project binaries compiled through `pwsh ./verify_all.ps1` |
| Strict project warnings | PASS | GCC 16.1.0 with `-Wall -Wextra -Wpedantic -Wconversion -Wshadow`; zero diagnostics |
| C++ unit tests | PASS | 24 PASS, 0 FAIL; V2 `UNIT` receipt with 24 named cases |
| Terminal scenario | PASS | BFS 20 m; Dijkstra 10 m; final invariant PASS |
| JSON export | PASS | 21 events; 17 nodes; 17 edge records; 34 directed arcs; public team attribution only |
| Repository validation | PASS | 153 publishable files checked for private identifiers, generated artifacts, local links, SVG metadata, report hashes, and evidence invariants |
| PDF integrity | PASS | Seven retained reports, 91 A4 pages; all files open and match the recorded SHA-256 values |
| ASan/UBSan | NOT_PROVIDED | No completed sanitizer receipt was available; no PASS result is inferred |
| Local static server | PASS | `index.html` and `data/demo.json` returned HTTP 200 from `127.0.0.1` |
| Desktop browser | PASS | `index.html` and `demo.html` at 1440 x 1000; zero horizontal overflow; JSON request 200; zero console errors or warnings |
| Responsive browser | PASS | Both pages at 390 x 844; zero horizontal overflow; no clipped or overlapping panels in rendered screenshots |
| Interaction | PASS | Algorithm-view toggle and Next-event control updated the active view and advanced from event 1 to event 2 |

## Interface evidence review

- The main page reports 17 graph nodes, 17 edge records, 21 C++ events, and 24 of 24 passing tests.
- The presentation page groups all 21 events into eight stages and shows the final 7 of 11 occupied slots, seven active sessions, zero holding vehicles, zero waiting vehicles, and invariant PASS.
- BFS displays one edge and 20 m; Dijkstra displays three edges and 10 m. Both values come from the C++ event output.
- The desktop and mobile renders keep text inside their cards, tables, controls, graph, and evidence rail.
- The public team block contains one generic Group 08 attribution. Other members' names and student identifiers are not exported.
- The browser displays `NOT_PROVIDED` for sanitizer evidence and gives the recorded reason.

## Architecture-boundary audit

- JavaScript does not implement BFS, Dijkstra, Hash Table, Queue, Stack, Min-Heap, Levenshtein Distance, Merge Sort, fee calculation, or parking decisions.
- The C++17 executable produces `web/data/demo.json`; JavaScript formats and replays the supplied paths, decisions, and snapshots.
- `serve.py` uses Python's static HTTP server on loopback and exposes no business endpoint.
- The site uses local HTML, CSS, JavaScript, JSON, SVG, and PNG assets. It requires no framework, package manager, database, or CDN.

## Recorded limitations

- The current verification has no completed ASan/UBSan receipt, so sanitizer status remains `NOT_PROVIDED`.
- CMake, GNU Make, and physical macOS/Linux environments were not rerun in this publication pass. The canonical repository gate used PowerShell with GCC/G++ on Windows; GitHub Actions repeats that script on Ubuntu.
- This is an academic simulation. The evidence does not establish a production deployment, real camera integration, physical sensor integration, or university infrastructure access.

`PASS` is used only when supported by a command result, parsed artifact, or inspected browser render from the current publication pass.
