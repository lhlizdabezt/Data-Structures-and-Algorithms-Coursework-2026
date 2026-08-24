# Lab 07 - Stack and Queue

- **Student:** Luong Hai Long
- **Student ID:** 22207056
- **Course:** Data Structures and Algorithms Laboratory

This C++17 program implements a stack and queue with linked nodes. It does not use `std::stack`, `std::queue`, `std::deque`, `std::list`, or `std::vector`. The executable checks each required operation and validates an ASCII palindrome algorithm with two queues.

Palindrome comparisons are exact and case-sensitive; spaces and punctuation are not removed. An empty string is rejected as invalid input.

## Build and run

```powershell
New-Item -ItemType Directory -Force .\outputs | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -O2 `
  -finput-charset=UTF-8 -fexec-charset=UTF-8 `
  .\Bai07_LuongHaiLong_22207056.cpp `
  -o .\outputs\Bai07_LuongHaiLong_22207056.exe

.\outputs\Bai07_LuongHaiLong_22207056.exe
```

## Rebuild the archived report

Run these commands from `report-source`:

```powershell
typstyle --check .\config.typ
typstyle --check .\main.typ
typst compile .\main.typ ..\BaoCao_Bai07_LuongHaiLong_22207056.pdf
```

The submitted PDF and its Typst source preserve the original Vietnamese report so the archived artifact remains reproducible. Repository-facing documentation and current console output are maintained in US English.
