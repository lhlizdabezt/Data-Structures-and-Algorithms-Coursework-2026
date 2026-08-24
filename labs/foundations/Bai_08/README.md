# Lab 08 - Binary Trees and Binary Search Trees

Source: `src\bai08.c`

Build and run:

```powershell
New-Item -ItemType Directory -Force outputs | Out-Null
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 src\bai08.c -o outputs\bai08.exe
.\outputs\bai08.exe
```

## Representation notes

- The binary-tree preorder file includes null markers. The implementation uses `-1` as the null sentinel because preorder values alone cannot reconstruct an arbitrary tree.
- The binary-search-tree inorder file contains a sorted sequence used to construct a height-balanced BST.

Sample data:

- `data\tree_preorder.txt`
- `data\bst_inorder.txt`
