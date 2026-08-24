# Lab 09 Theory: Concise Answers

1. Define `struct Student` with `name`, `id`, and `scores[5]`, plus a function that computes the mean score.
2. Read each field with `fgets` or `scanf`, then validate string lengths and score ranges.
3. Use a linear scan, or binary search when the records are already sorted by student ID.
4. After locating the record by student ID, overwrite its `name` field.
5. Max-heap Heap Sort orders by GPA by repeatedly moving the largest item to the end, producing ascending order.
6. Merge Sort divides the collection, sorts each half, and merges the halves by ascending GPA.
7. Radix Sort processes student-ID digits from right to left while preserving stability at every pass.
8. Shell Sort is insertion sort over decreasing gaps, ending with `gap = 1`.
9. A doubly linked-list node stores `prev`, `next`, and student data; insertion and deletion must update both links.
10. Quick Sort on a doubly linked list can partition by GPA and swap node payloads.
11. Merge Sort on a doubly linked list uses slow and fast pointers to split the list, then merges the halves while updating `prev` links.
12. Insertion Sort on a doubly linked list inserts each node into its GPA-ordered position.
13. Generate a file of 10,000 integers with `rand()` and `fprintf`.
14. Read the file with an `fscanf` loop and store the values in a dynamically allocated array.
15. Apply Shell Sort to that array with a decreasing sequence such as Knuth's `1, 4, 13, ...` gaps.
16. To append, connect `last->next` and `new->prev`; to remove the head, replace `first` and clear its new `prev` link.
17. Find a student ID by traversing from `first` to `NULL` and comparing IDs with `strcmp`.
18. Merge Sort suits linked lists because it requires no indexed access and rearranges nodes through splitting and merging.
19. Heap Sort and Merge Sort run in O(n log n). Quick Sort averages O(n log n). Insertion Sort works well on nearly sorted data but has O(n^2) worst-case time.
20. Radix Sort suits fixed-length student IDs: it is stable and runs in O(dn), but requires keys with a defined digit or character domain.
