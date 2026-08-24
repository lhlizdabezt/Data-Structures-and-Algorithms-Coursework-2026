# 4. Alignment with the Course Lectures

Five decks in `Bài giảng lý thuyết-20260716.zip`, totaling 380 slides, were
reviewed.

## Material applied directly

| Lecture deck | Relevant slides | Application in the project |
|---|---:|---|
| `Danh-sach-lien-ket.pptx` | 15–73 | Nodes, singly linked lists, search/erase, and deallocation |
| `Danh-sach-lien-ket.pptx` | 118–131 | Merge Sort on lists and dynamic data |
| `Danh-sach-lien-ket.pptx` | 153–172 | Stack, LIFO, and `O(1)` push/pop |
| `Danh-sach-lien-ket.pptx` | 173–191 | Queue, FIFO, front/rear, and `O(1)` linked-queue operations |
| `Heap-sort_Min.pptx` | 2–17 | Min-Heap and parent/child relationships |
| `Heap-sort_Shell-sort.pptx` | 23–27 | Sift/Shift, Heap, and `O(n log n)` |
| `Merge_Sort_Radix_Sort.pptx` | 1–18 | Merge Sort `O(n log n)`, stability, and auxiliary memory |
| `Tim-kiem-sap-xep.ppt` | 3–20 | Linear/binary search and Big-O analysis |
| `Tim-kiem-sap-xep.ppt` | 78–91 | Partitioning concepts and algorithm evaluation |

## Required material not covered by the provided ZIP

- Hash Tables and collision handling/rehashing.
- Graph representation, BFS, and Dijkstra.
- Priority Queue as an abstract data type.
- Fuzzy Search, String Matching, and Levenshtein Distance.
- CSV parsing, testing, modularization, and RAII.

These topics are required directly by Project 11, so the project implements and
explains them even though they do not appear in the provided lecture ZIP.

## Pseudocode details that require careful implementation

Some slide examples are abbreviated pseudocode. The working C++ implementation
addresses the following details explicitly:

1. A linked-list Stack must update `top` and transfer ownership before
   returning the result.
2. A Queue empty-state condition must compare each variable explicitly in C++.
3. A Linked Queue must attach each new node through `rear` for `O(1)` enqueue.
4. Removing the last element with `DeQueue` must reset both `front` and
   `rear`.
5. A Heap must use either 0-based or 1-based index formulas consistently.

The project resolves these points as follows:

- The Queue stores an owning `unique_ptr head` and a non-owning raw `tail`;
  insertion links through `tail->next`.
- Dequeuing the last element sets `tail` to `nullptr`.
- Stack pop updates `top` before the node is destroyed automatically.
- The 0-based Heap uses `left=2*i+1`, `right=2*i+2`, and
  `parent=(i-1)/2`.
- RAII manages every owned node; the project does not mix `malloc/free` with
  `std::string`.

## Coding-style differences to explain during the defense

The lectures primarily use `typedef struct`, free functions, arrays, and raw
pointers. The project uses classes, templates, namespaces, and RAII, but it
**does not replace the algorithms with STL containers**.

Rationale:

- A template allows one Binary Heap to serve both Dijkstra and overflow
  priority.
- A class maintains invariants and prevents the UI from modifying internal
  structures directly.
- `unique_ptr` still supports a custom linked-list implementation while making
  ownership explicit and preventing leaks.
- Direct tests of each abstract data type show that the implementation does not
  merely call an existing library container.

If the Instructor requires a fully procedural style, an appendix can provide
the following mapping:

| Lecture name | Project name |
|---|---|
| `Init` | default constructor |
| `Empty` | `empty()` |
| `EnQueue` | `enqueue()` |
| `DeQueue` | `dequeue()` |
| `Push`, `Pop`, `Top` | `push()`, `pop()`, `top()` |
| `Shift` | `siftUp()`, `siftDown()` |
| `Search` | `find()` |
| `Remove` | `erase()` |
