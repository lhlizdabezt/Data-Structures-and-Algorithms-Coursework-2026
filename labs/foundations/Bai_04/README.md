# Lab 04 - Advanced Sorting Algorithms

Source: `src\bai04.c`

Build and run:

```powershell
New-Item -ItemType Directory -Force outputs | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src\bai04.c -o outputs\bai04.exe
.\outputs\bai04.exe
```

## Implemented exercises

- Heap Sort, Shell Sort, and distribution-and-merge Merge Sort.
- Radix Sort for nonnegative integers.
- Identify increasing runs and apply Natural Merge Sort.
- Process student records with descending Heap Sort by student ID and ascending Shell Sort by GPA using the `3h + 1` gap sequence.
