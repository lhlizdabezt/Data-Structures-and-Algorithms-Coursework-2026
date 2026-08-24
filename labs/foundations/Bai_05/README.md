# Lab 05 - Linked Lists

Source: `src\bai05.c`

Build and run:

```powershell
New-Item -ItemType Directory -Force outputs | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src\bai05.c -o outputs\bai05.exe
.\outputs\bai05.exe
```

## Implemented exercises

- Singly linked list operations: `GetNode`, `AddFirst`, `AddLast`, `SearchNode`, `AddAfter`, `PrintList`, `RemoveFirst`, and `RemoveLast`.
- Doubly linked list file I/O and partitioning records with GPA below 5.0 into a second list.
