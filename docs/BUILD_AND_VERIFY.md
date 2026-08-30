# Build and Verification Guide

## Toolchain

- GCC and G++ with C11 and C++17 support
- PowerShell 7 or Windows PowerShell 5.1
- Python 3.10 or later

The scripts resolve `gcc`, `g++`, and `python` from `PATH`. On Windows, MSYS2 UCRT64 is a suitable toolchain.

## Build all source targets

From the repository root:

```powershell
pwsh ./build_all.ps1
```

The script creates `.build/`, compiles all nine foundation labs and the seven selected advanced submissions, and builds both Smart Campus Parking executables. It stops on the first compiler failure.

## Run verification

```powershell
pwsh ./verify_all.ps1
```

Verification performs three independent checks:

1. builds all configured targets with warnings enabled;
2. runs the Lab 02 source record against its synthetic input and the Smart Campus Parking unit-test executable against repository data; and
3. checks repository links, checksums, generated-file exclusions, and public privacy rules.

The expected project result is `24 PASS, 0 FAIL`. Sanitizer evidence is separate and is not inferred from an ordinary unit-test run.

## Run the Lab 02 source record

The Lab 02 example reads `data/input.txt` from its own directory. The public sample preserves the field structure without republishing the original student records.

```powershell
Set-Location ./labs/advanced/Bai02_BatBuoc3_NangCao_LuongHaiLong_22207056
@('7.50', '10000002') | ../../../.build/advanced/lab02-searching-records.exe
```

The deterministic sample prints one student record for the requested average and confirms three increasing runs.

## Run the Smart Campus Parking demo

```powershell
./.build/smart-campus-parking/smart_parking.exe `
  --demo `
  --data-dir ./projects/smart-campus-parking/data
```

Regenerate the static evidence file:

```powershell
./.build/smart-campus-parking/smart_parking_tests.exe `
  --evidence-out ./.build/smart-campus-parking/test-evidence.txt `
  --suite UNIT

./.build/smart-campus-parking/smart_parking.exe `
  --data-dir ./projects/smart-campus-parking/data `
  --export-json ./projects/smart-campus-parking/web/data/demo.json `
  --test-evidence ./.build/smart-campus-parking/test-evidence.txt
```

Serve the viewer locally:

```powershell
python ./projects/smart-campus-parking/web/serve.py --no-open --port 8000
```

Open `http://127.0.0.1:8000/`. Do not open the HTML through `file://`; browsers block the JSON request in that mode.

## Common problems

### Compiler not found

Install GCC/G++ or add the toolchain directory to `PATH`. Reopen the terminal, then confirm with `gcc --version` and `g++ --version`.

### Data file not found

Run each executable from the directory documented by its local README, or pass the Smart Campus data directory explicitly.

### Sanitizer unavailable

An unavailable ASan/UBSan runtime is not a unit-test failure. Keep the sanitizer field as `NOT_PROVIDED`; never relabel it as a pass.
