# Lab 06 - Sorting Linked Lists

Source: `src\bai06.c`

Build and run:

```powershell
New-Item -ItemType Directory -Force outputs | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src\bai06.c -o outputs\bai06.exe
.\outputs\bai06.exe
```

## Implemented exercises

- Interchange Sort and Bubble Sort by swapping node payloads.
- Selection Sort, Quick Sort, and Radix Sort by relinking nodes.
- Read records from `data\data.txt`, validate each result, and write it to `outputs`.
