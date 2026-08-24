# Lab 02 - Search Algorithms

Source: `src\bai02.c`

Build and run:

```powershell
New-Item -ItemType Directory -Force outputs | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src\bai02.c -o outputs\bai02.exe
.\outputs\bai02.exe
```

## Implemented exercises

- Find every prime number in an array.
- Find the longest contiguous strictly increasing subsequence.
- Count increasing runs in an array.
- Read student records from `data\input.txt`.
- Find the earliest date of birth, match a GPA, and locate a student ID with binary search.
