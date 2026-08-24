# Lab 07 - Stacks and Queues

Source: `src\bai07.c`

Build and run:

```powershell
New-Item -ItemType Directory -Force outputs | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src\bai07.c -o outputs\bai07.exe
.\outputs\bai07.exe
```

## Implemented exercises

- Linked-list stack operations: `Push`, `Pop`, `Empty`, and `Top`.
- Linked-list queue operations: `EnQueue`, `DeQueue`, `Empty`, and `Front`.
- Validate balanced delimiters with a stack.
- Test palindromes with a linked-list queue.
