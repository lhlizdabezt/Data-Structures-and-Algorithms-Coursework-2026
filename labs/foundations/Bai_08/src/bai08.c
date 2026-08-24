#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#define MAX_VALUES 1000

typedef struct TNode {
    int data;
    struct TNode *left;
    struct TNode *right;
} TNode;

typedef TNode *Tree;

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct BinaryTreeADT {
    Node *root;
} *BinaryTree;

static void ensure_dir(const char *path) {
#ifdef _WIN32
    _mkdir(path);
#else
    mkdir(path, 0777);
#endif
}

static Tree NewTNode(int x) {
    Tree p = (Tree)malloc(sizeof(TNode));
    if (!p) {
        return NULL;
    }
    p->data = x;
    p->left = NULL;
    p->right = NULL;
    return p;
}

static Tree ReadPreorder(FILE *f) {
    int x;
    if (fscanf(f, "%d", &x) != 1) {
        return NULL;
    }
    if (x == -1) {
        return NULL;
    }
    Tree root = NewTNode(x);
    if (!root) {
        return NULL;
    }
    root->left = ReadPreorder(f);
    root->right = ReadPreorder(f);
    return root;
}

static Tree createTree(char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        return NULL;
    }
    Tree t = ReadPreorder(f);
    fclose(f);
    return t;
}

static void Preorder(Tree t) {
    if (!t) {
        return;
    }
    printf("%d ", t->data);
    Preorder(t->left);
    Preorder(t->right);
}

static void Inorder(Tree t) {
    if (!t) {
        return;
    }
    Inorder(t->left);
    printf("%d ", t->data);
    Inorder(t->right);
}

static void Postorder(Tree t) {
    if (!t) {
        return;
    }
    Postorder(t->left);
    Postorder(t->right);
    printf("%d ", t->data);
}

static void DestroyTree(Tree t) {
    if (!t) {
        return;
    }
    DestroyTree(t->left);
    DestroyTree(t->right);
    free(t);
}

static Node *NewNode(int x) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (!p) {
        return NULL;
    }
    p->data = x;
    p->left = NULL;
    p->right = NULL;
    return p;
}

static Node *BuildBalancedFromSorted(int a[], int left, int right) {
    if (left > right) {
        return NULL;
    }
    int mid = left + (right - left) / 2;
    Node *root = NewNode(a[mid]);
    if (!root) {
        return NULL;
    }
    root->left = BuildBalancedFromSorted(a, left, mid - 1);
    root->right = BuildBalancedFromSorted(a, mid + 1, right);
    return root;
}

static BinaryTree MakeBinaryTree(Node *root) {
    BinaryTree t = (BinaryTree)malloc(sizeof(struct BinaryTreeADT));
    if (!t) {
        return NULL;
    }
    t->root = root;
    return t;
}

static BinaryTree createBinaryTree(char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        return NULL;
    }
    int a[MAX_VALUES];
    int n = 0;
    while (n < MAX_VALUES && fscanf(f, "%d", &a[n]) == 1) {
        ++n;
    }
    fclose(f);
    return MakeBinaryTree(BuildBalancedFromSorted(a, 0, n - 1));
}

static void TraversalLevel(BinaryTree t) {
    if (!t || !t->root) {
        return;
    }
    Node *queue[MAX_VALUES];
    int front = 0;
    int rear = 0;
    queue[rear++] = t->root;

    while (front < rear) {
        Node *p = queue[front++];
        printf("%d ", p->data);
        if (p->left) {
            queue[rear++] = p->left;
        }
        if (p->right) {
            queue[rear++] = p->right;
        }
    }
}

static Node *SearchNodeAt(Node *root, int x) {
    if (!root) {
        return NULL;
    }
    if (root->data == x) {
        return root;
    }
    Node *left = SearchNodeAt(root->left, x);
    if (left) {
        return left;
    }
    return SearchNodeAt(root->right, x);
}

static Node *SearchNode(BinaryTree t, int x) {
    if (!t) {
        return NULL;
    }
    return SearchNodeAt(t->root, x);
}

static bool hasLeft(BinaryTree t, int x) {
    Node *p = SearchNode(t, x);
    return p && p->left;
}

static bool hasRight(BinaryTree t, int x) {
    Node *p = SearchNode(t, x);
    return p && p->right;
}

static BinaryTree Left(BinaryTree t, int x) {
    Node *p = SearchNode(t, x);
    if (!p || !p->left) {
        return NULL;
    }
    return MakeBinaryTree(p->left);
}

static BinaryTree Right(BinaryTree t, int x) {
    Node *p = SearchNode(t, x);
    if (!p || !p->right) {
        return NULL;
    }
    return MakeBinaryTree(p->right);
}

static void DestroyNodeTree(Node *root) {
    if (!root) {
        return;
    }
    DestroyNodeTree(root->left);
    DestroyNodeTree(root->right);
    free(root);
}

static void DestroyBinaryTree(BinaryTree t) {
    if (!t) {
        return;
    }
    DestroyNodeTree(t->root);
    free(t);
}

int main(void) {
    ensure_dir("outputs");
    printf("LAB 08 - BINARY TREES AND BINARY SEARCH TREES\n\n");

    Tree t = createTree("data/tree_preorder.txt");
    printf("Binary tree reconstructed from preorder data with -1 null sentinels\n");
    printf("Preorder: ");
    Preorder(t);
    printf("\nInorder: ");
    Inorder(t);
    printf("\nPostorder: ");
    Postorder(t);
    printf("\n\n");

    BinaryTree bst = createBinaryTree("data/bst_inorder.txt");
    printf("Height-balanced BST constructed from sorted inorder data\n");
    printf("Level-order: ");
    TraversalLevel(bst);
    printf("\n");

    int x = 10;
    Node *found = SearchNode(bst, x);
    printf("Search for %d: %s\n", x, found ? "found" : "not found");
    printf("Does node %d have a left child? %s\n", x, hasLeft(bst, x) ? "true" : "false");
    printf("Does node %d have a right child? %s\n", x, hasRight(bst, x) ? "true" : "false");

    BinaryTree left = Left(bst, x);
    BinaryTree right = Right(bst, x);
    printf("Level-order traversal of node %d's left subtree: ", x);
    TraversalLevel(left);
    printf("\nLevel-order traversal of node %d's right subtree: ", x);
    TraversalLevel(right);
    printf("\n");

    free(left);
    free(right);
    DestroyTree(t);
    DestroyBinaryTree(bst);
    return 0;
}
