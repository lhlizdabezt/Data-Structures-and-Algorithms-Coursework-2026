# Web evidence system design

## Objective

The website supports the presentation without becoming a second implementation.
The C++17 `ParkingSystem` remains the sole source of truth for algorithms,
decisions, and state. A versioned, read-only JSON file defines the interface.

## Execution flow

```text
nodes.csv + edges.csv + fees.cfg + camera_logs.csv
                       |
                       v
              DataLoader C++17
                       |
                       v
      ParkingGraph + ParkingSystem + custom data structures
                       |
                       v
          exportCanonicalDemo(request)
                       |
             snapshot + event log
                       |
                       v
              web/data/demo.json
                       |
                  static HTTP GET
                       |
                       v
       HTML + CSS + JavaScript visualizer
```

## Responsibility boundaries

### C++17 core

- Load and validate data.
- Run BFS, Dijkstra, Hash Table, Queue, Stack, Min-Heap, Levenshtein, and Merge Sort.
- Process check-in, overflow, waiting, relocation, check-out, admission, and fees.
- Capture state before and after each operation.
- Write JSON with complete escaping and deterministic field order.
- Validate test receipts before adding test results to JSON.

### Web visualizer

- Fetch data and validate the schema and generator.
- Format dates, numbers, and VND for display.
- Draw the supplied vertices, edges, and paths.
- Replay the event log by index.
- Adapt the layout for laptops, projectors, and small screens.

### Python static server

- Bind to loopback.
- Serve files under `web/` with the standard library.
- Add security headers and `Cache-Control: no-store` for `demo.json`.
- Do not import `ParkingSystem`, run subprocesses, or expose a business API.

## Event model

Each event contains `sequence`, `logicalStep`, `timestamp`, `eventType`, `title`,
`description`, `input`, `output`, `affectedEntities`, `beforeState`, and
`afterState`. Full snapshots make the JSON larger than a delta log, but they fit
the project scale and let the lecturer inspect each step without reconstructing state.

The event log is presentation evidence, not domain event sourcing.
`ParkingSystem` retains authoritative state; the website does not rebuild the
domain from the log.

## Reproducibility and evidence integrity

- The scenario clock is fixed at `2026-07-16 08:00:00 UTC+07:00`. The exporter
  performs civil-time conversion independently of the Windows/macOS/Linux time zone.
- The file-generation timestamp records the actual export time.
- Test results are accepted only from a `SMART_PARKING_TEST_EVIDENCE_V2` receipt.
- The test binary writes a `SANITIZER` receipt only when the target has a
  compile-time marker and the compiler confirms AddressSanitizer instrumentation.
  The receipt also records `instrumentation=ASAN_UBSAN` for exporter validation.
- Missing evidence retains the `NOT_PROVIDED` status.
- The exporter has no fallback values for routes, fees, fuzzy matches,
  Queue/Stack order, or invariants.

## Frontend security

- JSON enters the DOM through `textContent` and `createElement`; `innerHTML` is not used.
- The frontend uses no `eval`, `new Function`, inline script, or CDN.
- The Content Security Policy restricts all resources to `self`.
- The server accepts no host outside loopback.
- No endpoint executes commands, uploads content, or writes files.

## WebAssembly extension

WebAssembly is an extension path only. If new input must run in the browser, the
adapter must compile the same C++ core to WebAssembly and preserve the contract.
The current JSON-first version remains the verified baseline and must not be
replaced with JavaScript domain logic.
