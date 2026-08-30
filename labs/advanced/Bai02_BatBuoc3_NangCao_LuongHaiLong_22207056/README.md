# Lab 02 - Searching and Record Operations

This personal C11 submission covers the required increasing-run count and an advanced student-record exercise: file parsing, earliest-birth selection, GPA matching, insertion sorting by identifier, and binary search.

The original report, submitted ZIP, execution log, and source input are not republished because they contain third-party student identifiers. The supplied [`data/input.txt`](data/input.txt) is a synthetic, privacy-safe replacement with the same field layout:

```text
day/month/year;numeric identifier;display name;GPA
```

Build and run from this directory:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src/bai02.c -o bai02.exe
@('7.50', '10000002') | .\bai02.exe
```

The public source routes its input lookup to `data/input.txt`; the algorithm and original console messages are otherwise retained from the submitted source. Repository documentation and captions are provided in US English.
