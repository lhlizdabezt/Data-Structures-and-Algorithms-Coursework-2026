# Lab 08 - Student Records in a Binary Search Tree

- **Student:** Luong Hai Long
- **Student ID:** 22207056
- **Class:** 24DTV_DKD2

The C++17 program loads 10 student records into a binary search tree keyed by student ID. It verifies insertion, three traversal orders, exact ID and name searches, GPA and birth-date filters, and deletion by ID, name, or birth date. The built-in suite contains 15 checks.

## Build and run

Run these commands from this directory:

```powershell
New-Item -ItemType Directory -Force .\outputs | Out-Null
g++ -std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -O2 `
  .\Bai08_LuongHaiLong_22207056.cpp `
  -o .\outputs\Bai08_LuongHaiLong_22207056.exe

.\outputs\Bai08_LuongHaiLong_22207056.exe
```

The executable must run from this directory so it can resolve `data/students.txt`.

## Rebuild the archived report

```powershell
typst compile .\report-source\main.typ `
  .\BaoCao_Bai08_LuongHaiLong_22207056.pdf `
  --root .
```

The submitted PDF and its Typst source preserve the original Vietnamese report so the archived artifact remains reproducible. Repository-facing documentation and current console output are maintained in US English.
