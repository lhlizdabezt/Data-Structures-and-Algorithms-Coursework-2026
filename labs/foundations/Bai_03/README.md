# Lab 03 - Elementary Sorting Algorithms

Source: `src\bai03.c`

Build and run:

```powershell
New-Item -ItemType Directory -Force outputs | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src\bai03.c -o outputs\bai03.exe
.\outputs\bai03.exe
```

## Implemented exercises

- Interchange Sort, Selection Sort, Insertion Sort, Bubble Sort, Quick Sort.
- Read an array from a file and write each sorted result to `outputs`.
- Count Selection Sort comparisons in ascending and descending order.
- Measure Insertion Sort execution time.
- Process student records: Bubble Sort by GPA, Quick Sort by date of birth, and sort by student ID or name.
