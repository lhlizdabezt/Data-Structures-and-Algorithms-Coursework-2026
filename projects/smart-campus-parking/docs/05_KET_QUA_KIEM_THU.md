# 5. Confirmed Test Results

- **Retest date:** 2026-08-24
- **Environment:** Windows, PowerShell, GCC 16.1.0 from MSYS2 UCRT64, C++17

## Strict warning build

```bash
make -B all
```

Compiler flags:

```text
-std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow
```

Result: successful build with **0 warnings**.

## Standard tests

```bash
./build/smart_parking_tests
```

Exact output:

```text
Result: 24 PASS, 0 FAIL
```

Coverage includes unit tests for the data structures, algorithms, parser,
integrated business workflows, invariants, and a 10,000-key Hash Table stress
test.

The regression test confirms three conditions together: a pending relocation
is served before later Queue entries when another Lecturer space becomes
available; a waiting Student vehicle does not bypass Lecturer demand; and
canceling a plan does not remove the earliest overflow candidate from the Heap.
The relocation suite also verifies that Lecturer billing begins at confirmation
and space assignment, excluding the confirmation wait.

The relocation test also loads `data/test_component_nodes.csv` and
`data/test_component_edges.csv`, which define two gates, `GATE_A` and
`GATE_B`, in disconnected components. `OVER_A` arrives first but is
unreachable from `GATE_B`, so the Heap selects `OVER_B`, and confirmation
succeeds. `GATE_A` can then create a plan for `OVER_A`, proving that the
temporarily popped entry was reinserted. The system-wide invariant still holds.
This scenario remains part of the existing relocation test, so the total stays
at 24 tests.

## AddressSanitizer + UndefinedBehaviorSanitizer

```bash
make sanitize
```

Additional flags:

```text
-O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer
```

Result on the final verification toolchain:

```text
NOT_PROVIDED
```

The current linker lacks the `-lasan` and `-lubsan` runtimes, so it cannot
produce a sanitizer receipt. A result from another run must not be used to
change this status to PASS.

## Automated demo

```bash
./build/smart_parking --demo
```

Observed results:

- BFS: 20 m; Dijkstra: 10 m.
- The Student overflow vehicle parks in `LM03`.
- The next vehicle enters the FIFO Queue.
- The Min-Heap selects `SV-OVER`.
- The Stack pushes `LM01, LM02` and pops `LM02, LM01`.
- Fuzzy Search matches `59-X1.123.4S` to `59X112345` at distance 1.
- Check-out after 61 minutes costs VND 10,000 under the sample configuration.
- A vehicle in the holding area receives a space before a vehicle in the Queue.
- Final demo invariant: PASS.

The integration tests also call `validateInvariants()` to verify the
bidirectional Hash indexes, enabled spaces and vehicle-type compatibility, and
exactly one holding-Queue occurrence per `Holding` session. The pending
Lecturer request must have no active session or Queue entry, while its plan
must refer to a valid overflow target with the same vehicle type.

## Reverification before submission

```bash
make -B all
make test
make demo
make web-data
```

Run `make sanitize` only when the toolchain provides the required runtimes.
After changing source code or sample data, rerun every available command and
update the date, results, and evidence limitations in this document.
