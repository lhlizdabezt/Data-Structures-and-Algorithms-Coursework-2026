<div align="center">
  <img src="assets/course-hero.svg" alt="Data Structures and Algorithms Coursework 2026" width="100%">
</div>

<div align="center">

[![Repository validation](https://github.com/lhlizdabezt/Data-Structures-and-Algorithms-Coursework-2026/actions/workflows/validate.yml/badge.svg)](https://github.com/lhlizdabezt/Data-Structures-and-Algorithms-Coursework-2026/actions/workflows/validate.yml)
[![C11](https://img.shields.io/badge/C-11-1f4e79?style=flat-square&logo=c)](https://www.open-std.org/jtc1/sc22/wg14/)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-1f4e79?style=flat-square&logo=cplusplus)](https://isocpp.org/)
[![Academic work](https://img.shields.io/badge/scope-academic%20coursework-8b1e3f?style=flat-square)](#academic-use-and-authorship)
[![Latest release](https://img.shields.io/github/v/release/lhlizdabezt/Data-Structures-and-Algorithms-Coursework-2026?style=flat-square&color=2f6f5e)](https://github.com/lhlizdabezt/Data-Structures-and-Algorithms-Coursework-2026/releases/latest)

</div>

# Data Structures and Algorithms Coursework 2026

This repository presents verified coursework from the Data Structures and Algorithms laboratory at VNUHCM-University of Science. It combines nine C11 foundation labs, seven advanced student submissions, reproducible reports, and a C++17 Smart Campus Parking team project.

This edition includes authored solutions and reproducible evidence. The foundation lab and Lab 02 search examples use synthetic student fixtures. Course handouts, binaries, and generated logs are outside the repository.

## Verified snapshot

| Evidence | Current result | Reproduce |
|---|---:|---|
| Foundation labs | 9 C11 programs compile with strict warnings | `pwsh ./build_all.ps1` |
| Advanced submissions | 7 focused C/C++ exercises and reports | See [`labs/advanced`](labs/advanced) |
| Retained reports | 11 PDFs, 144 pages, SHA-256 fingerprinted | [`docs/ARTIFACT_CHECKSUMS.sha256`](docs/ARTIFACT_CHECKSUMS.sha256) |
| Publication boundaries | Handouts, lecturer slides, raw team material, binaries, and peer data withheld | [`docs/COURSE_MATERIALS_REGISTER.md`](docs/COURSE_MATERIALS_REGISTER.md) |
| Smart Campus Parking | 24/24 C++ unit tests pass | `pwsh ./verify_all.ps1` |
| Route comparison | BFS: 20 m; Dijkstra: 10 m | Project deterministic demo |
| Evidence export | 21 events from the C++17 core | `web/data/demo.json` |
| Sanitizer receipt | Not provided on the current Windows toolchain | No success claim is inferred |

<div align="center">
  <img src="assets/course-map.svg" alt="Course coverage from foundations to a verified team project" width="96%">
</div>

## Repository map

```text
.
|-- labs/
|   |-- foundations/             # Nine compact C11 solutions
|   `-- advanced/                # Seven personal C/C++ submissions and reports
|-- projects/
|   `-- smart-campus-parking/    # Group 08 C++17 project, public edition
|-- reports/                     # Consolidated student report and Typst source
|-- assets/                      # English-only repository visuals
|-- docs/                        # Course map, verification, FAQ, source policy
|-- tools/                       # Repository validation utilities
|-- build_all.ps1                # Strict local build
`-- verify_all.ps1               # Tests and repository checks
```

## Laboratory coverage

| Lab | Core subject | Representative work |
|---:|---|---|
| 01 | C review, pointers, files, recursion | Pointer arrays, lexical sorting, recursive string operations |
| 02 | Searching | Prime filtering, monotonic runs, student lookup |
| 03 | Elementary sorting | Interchange, Selection, Insertion, Bubble, Quick Sort |
| 04 | Advanced sorting | Heap, Shell, Merge, Radix, Natural Merge Sort |
| 05 | Linked lists | Singly and doubly linked-list operations |
| 06 | Sorting linked records | Data-swap and link-rewiring strategies |
| 07 | Stack and Queue | Linked implementations, bracket checks, palindrome logic |
| 08 | Trees | Traversals and Binary Search Tree operations |
| 09 | Integrated review | Student records, sorting, linked structures, theory |

The detailed learning map and evidence boundaries are in [`docs/COURSE_MAP.md`](docs/COURSE_MAP.md).

## Added laboratory evidence

Lab 01 now includes its submitted three-page report, Typst source, and a rendered preview. The source documents the pointer, file-I/O, recursion, and Quick Sort exercises completed for the laboratory session. It remains in its original Vietnamese as a submitted academic artifact; its repository-facing description is English.

<div align="center">
  <a href="reports/BaoCao_Tuan1_LuongHaiLong_22207056.pdf">
    <img src="assets/lab-01-report-preview.png" alt="Rendered first page of the Lab 01 submitted report" width="62%">
  </a>
  <br>
  <sub>Lab 01 submitted report preview. Select the image to open the PDF.</sub>
</div>

The [Lab 02 searching report](labs/advanced/Bai02_BatBuoc3_NangCao_LuongHaiLong_22207056/lab-02-searching-report.pdf) explains increasing-run detection, record parsing, insertion sort, and binary search. The [C11 example](labs/advanced/Bai02_BatBuoc3_NangCao_LuongHaiLong_22207056/README.md) reproduces the reported results with synthetic student records.

The [Labs 02–09 technical report](reports/labs-02-to-09-technical-report.pdf) adds the algorithm walkthroughs, correctness arguments, complexity analysis, and execution results behind the [shorter lab summaries](reports/BaoCao_Form_Bai02_Bai09_TongHop_LuongHaiLong_22207056.pdf). The [editable Typst source](reports/labs-02-to-09-technical-report.typ) preserves the original technical prose. To rebuild the PDF from the repository root, run `typst compile --pdf-standard a-2u reports/labs-02-to-09-technical-report.typ reports/labs-02-to-09-technical-report.pdf`.

## [Smart Campus Parking project](projects/smart-campus-parking)

Smart Campus Parking is an academic simulation developed by Group 08 for class `24DTV_DKD2`. Lương Hải Long is one team member; this repository does not claim sole authorship. The C++ and web snapshots omit the roster. The report credits the team and withholds student identifiers.

The team's [12-slide defense deck](projects/smart-campus-parking/docs/Smart-Campus-Parking-Defense.pptx) preserves the original Vietnamese presentation and speaker notes. It explains how the implementation uses hash tables, linked queues and stacks, and a binary min-heap alongside a weighted graph. Photo attribution appears in the [project README](projects/smart-campus-parking#defense-presentation).

The [29-page team report](projects/smart-campus-parking/docs/Smart-Campus-Parking-Report.pdf) documents routing, relocation, and test coverage. The public edition retains the submitted Vietnamese prose and uses English diagram labels. Rebuild it from the [Typst source](projects/smart-campus-parking/docs/team-report/main.typ).

The C++17 core implements:

- separate-chaining Hash Tables for card/session and plate/card indices;
- linked FIFO Queues for role and vehicle categories;
- a linked Stack for narrow-lane relocation and LIFO restoration;
- a Binary Min-Heap for priority selection;
- an adjacency-list Graph with BFS and Dijkstra;
- Levenshtein top-three fuzzy matching; and
- stable Merge Sort for history output.

<div align="center">
  <img src="assets/evidence-pipeline.svg" alt="CSV inputs pass through the C++17 core into tests, JSON evidence, and a static viewer" width="96%">
</div>

The browser layer does not reimplement the algorithms. It replays versioned JSON produced by the C++ executable; Python or PowerShell only serves static files on loopback. There is no claim of real cameras, physical sensors, production deployment, or campus integration.

[Open the interactive evidence viewer](https://lhlizdabezt.github.io/Data-Structures-and-Algorithms-Coursework-2026/) to replay the 21-event scenario, inspect C++ input/output evidence, and compare the BFS and Dijkstra routes.

<div align="center">
  <img src="assets/smart-campus-parking-evidence.png" alt="Smart Campus Parking presentation mode showing 24 of 24 tests, 21 C++ events, and the weighted route comparison" width="96%">
  <br>
  <sub>Presentation mode rendered from the sanitized C++17 evidence export.</sub>
</div>

<div align="center">
  <img src="assets/route-comparison.svg" alt="BFS uses fewer edges while Dijkstra finds the shorter weighted route" width="96%">
</div>

## Build and verify

Requirements:

- GCC and G++ with C11 and C++17 support;
- PowerShell 7 or Windows PowerShell 5.1; and
- Python 3.10 or later for repository checks and the static demo server.

```powershell
git clone https://github.com/lhlizdabezt/Data-Structures-and-Algorithms-Coursework-2026.git
Set-Location Data-Structures-and-Algorithms-Coursework-2026
pwsh ./build_all.ps1
pwsh ./verify_all.ps1
```

Build outputs are written to `.build/` and are intentionally not tracked. See [`docs/BUILD_AND_VERIFY.md`](docs/BUILD_AND_VERIFY.md) for individual commands, expected results, and troubleshooting.

## Reports and original-language artifacts

Repository prose, metadata, code-facing instructions, and custom SVG assets use US English. Submitted reports retain their Vietnamese prose. The surrounding English documentation describes their scope, and the Smart Campus Parking report includes English diagram labels.

Lecturer-authored exam review and lecture decks are not redistributed here. [`docs/COURSE_MATERIALS_REGISTER.md`](docs/COURSE_MATERIALS_REGISTER.md) and [`docs/SOURCE_POLICY.md`](docs/SOURCE_POLICY.md) record what was inspected, included, consolidated, or withheld and why.

## Academic use and authorship

This is evidence of completed academic work, not an answer bank. Review the implementation and cite it when appropriate; do not submit copied material as your own. No repository-wide open-source license is granted because the archive contains individual and team coursework with different authorship boundaries. See [`NOTICE.md`](NOTICE.md).

Copy-ready IEEE and Harvard reference forms are available in [`docs/CITATION.md`](docs/CITATION.md).

## Contact

Luong Hai Long · Student ID `22207056` · Electronics and Telecommunications

- Email: [22207056@student.hcmus.edu.vn](mailto:22207056@student.hcmus.edu.vn) · [luonghailong.work@gmail.com](mailto:luonghailong.work@gmail.com)
- Tel/Zalo: [+84 988 114 708](tel:+84988114708)
- [LinkedIn](https://www.linkedin.com/in/lhlizdabezt) · [Facebook](https://www.facebook.com/wageseadrake) · [Instagram](https://www.instagram.com/lhlizdabezt) · [YouTube](https://www.youtube.com/@lhlizdabezt) · [TikTok](https://www.tiktok.com/@wageseadrake)

The profile-view counter belongs only in the [`lhlizdabezt/lhlizdabezt`](https://github.com/lhlizdabezt/lhlizdabezt) profile README and is intentionally not duplicated here.
