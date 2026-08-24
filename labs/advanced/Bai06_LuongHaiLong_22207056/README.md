# Lab 06 - Sorting Linked Lists

- **Student:** Luong Hai Long
- **Student ID:** 22207056
- **Course:** Data Structures and Algorithms Laboratory

## Scope

- Required work: Interchange Sort by GPA, Bubble Sort by age, Selection Sort by age, and Quick Sort by GPA.
- Advanced Exercise 1: Merge Sort by ascending GPA through link operations.
- Advanced Exercise 2: LSD Radix Sort by ascending student ID through link operations.

The test data contains eight student records. Each run checks ordering, record-count preservation, and successful output-file creation.

## Build and run

```powershell
New-Item -ItemType Directory -Force .\outputs | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 .\Bai06_LuongHaiLong_22207056.c -o .\outputs\Bai06_LuongHaiLong_22207056.exe
.\outputs\Bai06_LuongHaiLong_22207056.exe
```

The program reads `data/data.txt`, writes six result files under `outputs/`, and prints `FINAL RESULT: PASS` when all checks succeed.

## Verified behavior

- Interchange Sort, Quick Sort, and Merge Sort produce the same ascending-GPA order.
- Bubble Sort and Selection Sort produce the same ascending-age order.
- Radix Sort orders student IDs from `22207008` through `22207099`.
- Every output file is nonempty and contains all eight records.

The submitted PDF and its Typst source preserve the original Vietnamese report so the archived artifact remains reproducible. Repository-facing documentation and current console output are maintained in US English.
