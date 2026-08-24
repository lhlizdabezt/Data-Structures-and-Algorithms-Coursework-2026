# Lab 09 - Comprehensive Review

Source: `src\bai09.c`

Build and run:

```powershell
New-Item -ItemType Directory -Force outputs | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src\bai09.c -o outputs\bai09.exe
.\outputs\bai09.exe
```

## Implemented exercises

- Manage student records containing a name, student ID, and five subject scores.
- Find a record by student ID and update its name.
- Apply Heap Sort and Merge Sort by average score, and Radix Sort by student ID.
- Generate and reload 10,000 integers, then apply Shell Sort.
- Use a doubly linked list for insertion, deletion, lookup, Quick Sort, Merge Sort, and Insertion Sort by average score.
- See `ly_thuyet.md` for concise answers to 20 theory questions.
