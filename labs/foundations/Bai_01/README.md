# Lab 01 - Programming Techniques Review

Source: `src\bai01.c`

Build and run:

```powershell
New-Item -ItemType Directory -Force outputs | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src\bai01.c -o outputs\bai01.exe
.\outputs\bai01.exe
```

## Implemented exercises

- Read integers from a file into dynamic memory, sort them in ascending order, write the result, and print it.
- Exercise 2 focus: read strings into a `char **` array, sort them lexicographically with `strcmp`, write the result, and print it.
- Compute the sum from 1 to n and Fibonacci numbers recursively.
- Compute an array sum recursively and apply pointer-based Quick Sort.
- Exercise 5 focus: compute string length recursively and reverse a string with pointers and recursion.
- Compute a square matrix's main-diagonal sum and maximum element recursively.

Sample data:

- `data\numbers.txt`
- `data\strings.txt`
