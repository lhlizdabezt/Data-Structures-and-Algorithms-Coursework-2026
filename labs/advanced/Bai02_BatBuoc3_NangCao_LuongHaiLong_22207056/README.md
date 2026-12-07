# Lab 02 - Searching and Record Operations

This personal C11 submission covers the required increasing-run count and an advanced student-record exercise: file parsing, earliest-birth selection, GPA matching, insertion sorting by identifier, and binary search.

The [report PDF](lab-02-searching-report.pdf) and [Typst source](lab-02-searching-report.typ) explain the submitted algorithms. The public examples use the same synthetic records as [`data/input.txt`](data/input.txt). Each record has four fields.

```text
day/month/year;numeric identifier;display name;GPA
```

Build and run from this directory:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src/bai02.c -o bai02.exe
@('7.50', '10000002') | .\bai02.exe
```

The expected run counts three increasing runs, finds two records with a GPA of 7.50, and returns Student Two for ID `10000002`. Rebuild the five-page PDF with `typst compile --pdf-standard a-2u lab-02-searching-report.typ lab-02-searching-report.pdf` from this directory.
