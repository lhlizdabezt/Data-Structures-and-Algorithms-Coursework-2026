/*
 * Lab 06 - Sorting Linked Lists
 * Student: Luong Hai Long - Student ID: 22207056
 *
 * Each run loads data/data.txt into a fresh list, applies one sorting
 * algorithm, and writes the result under outputs.
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#define ID_LENGTH 8
#define GPA_EPSILON 0.0001f

typedef struct birth {
    unsigned char day;
    unsigned char month;
    unsigned int year;
} Birth;

typedef struct Student {
    char name[50];
    Birth birth;
    char studentID[ID_LENGTH + 1];
    float GPA;
} Student;

typedef struct NODE {
    Student data;
    struct NODE *next;
} NODE;

typedef struct LIST {
    NODE *first;
    NODE *last;
    int count;
} LIST;

typedef int (*StudentCompare)(Student a, Student b);
typedef void (*SortFunction)(LIST *l);

static void EnsureDirectory(const char *path) {
#ifdef _WIN32
    _mkdir(path);
#else
    mkdir(path, 0777);
#endif
}

static void InitList(LIST *l) {
    l->first = NULL;
    l->last = NULL;
    l->count = 0;
}

static NODE *CreateNode(Student x) {
    NODE *p = (NODE *)malloc(sizeof(NODE));
    if (p == NULL) {
        return NULL;
    }
    p->data = x;
    p->next = NULL;
    return p;
}

static int AppendNode(LIST *l, NODE *p) {
    if (p == NULL) {
        return 0;
    }

    p->next = NULL;
    if (l->first == NULL) {
        l->first = p;
        l->last = p;
    } else {
        l->last->next = p;
        l->last = p;
    }
    ++l->count;
    return 1;
}

static void ClearList(LIST *l) {
    NODE *p = l->first;
    while (p != NULL) {
        NODE *next = p->next;
        free(p);
        p = next;
    }
    InitList(l);
}

static int IsValidDate(unsigned int day, unsigned int month, unsigned int year) {
    if (year == 0 || month < 1 || month > 12 || day < 1 || day > 31) {
        return 0;
    }
    return 1;
}

static int IsValidStudentID(const char *id) {
    size_t length = strlen(id);
    if (length != ID_LENGTH) {
        return 0;
    }

    for (size_t i = 0; i < length; ++i) {
        if (!isdigit((unsigned char)id[i])) {
            return 0;
        }
    }
    return 1;
}

static int CompareDate(Birth a, Birth b) {
    if (a.year != b.year) {
        return a.year < b.year ? -1 : 1;
    }
    if (a.month != b.month) {
        return a.month < b.month ? -1 : 1;
    }
    if (a.day != b.day) {
        return a.day < b.day ? -1 : 1;
    }
    return 0;
}

/* Ascending GPA; use the student ID as a deterministic tie-breaker. */
static int CompareGpaAsc(Student a, Student b) {
    float difference = a.GPA - b.GPA;
    if (difference < -GPA_EPSILON) {
        return -1;
    }
    if (difference > GPA_EPSILON) {
        return 1;
    }
    return strcmp(a.studentID, b.studentID);
}

/* Ascending age places the younger student first, so later birth dates come first. */
static int CompareAgeAsc(Student a, Student b) {
    int dateOrder = CompareDate(a.birth, b.birth);
    if (dateOrder != 0) {
        return -dateOrder;
    }
    return strcmp(a.studentID, b.studentID);
}

static int CompareIDAsc(Student a, Student b) {
    return strcmp(a.studentID, b.studentID);
}

static void SwapStudent(Student *a, Student *b) {
    Student temporary = *a;
    *a = *b;
    *b = temporary;
}

static void PrintStudent(Student s) {
    printf("%-8s | %-18s | %02u/%02u/%04u | %.2f\n",
           s.studentID,
           s.name,
           (unsigned int)s.birth.day,
           (unsigned int)s.birth.month,
           s.birth.year,
           s.GPA);
}

static void PrintList(LIST l) {
    for (NODE *p = l.first; p != NULL; p = p->next) {
        PrintStudent(p->data);
    }
}

static int ReadFile(FILE *f, LIST *l) { // Read file records into linked storage.
    int n = 0;
    if (fscanf(f, "%d", &n) != 1 || n < 0) {
        return 0;
    }

    for (int i = 0; i < n; ++i) {
        Student s;
        unsigned int day;
        unsigned int month;
        unsigned int year;
        int fields = fscanf(f,
                            " %8[^;];%49[^;];%u/%u/%u;%f",
                            s.studentID,
                            s.name,
                            &day,
                            &month,
                            &year,
                            &s.GPA);

        if (fields != 6 || !IsValidStudentID(s.studentID) ||
            s.name[0] == '\0' || !IsValidDate(day, month, year) ||
            s.GPA < 0.0f || s.GPA > 10.0f) {
            return 0;
        }

        s.birth.day = (unsigned char)day;
        s.birth.month = (unsigned char)month;
        s.birth.year = year;

        if (!AppendNode(l, CreateNode(s))) {
            return 0;
        }
    }
    return 1;
}

static int LoadList(const char *filename, LIST *l) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return 0;
    }

    int ok = ReadFile(f, l);
    fclose(f);
    if (!ok) {
        ClearList(l);
    }
    return ok;
}

static void WriteFile(FILE *f, LIST l) { // Write records in current node order.
    fprintf(f, "%d\n", l.count);
    for (NODE *p = l.first; p != NULL; p = p->next) {
        fprintf(f,
                "%s;%s;%02u/%02u/%04u;%.2f\n",
                p->data.studentID,
                p->data.name,
                (unsigned int)p->data.birth.day,
                (unsigned int)p->data.birth.month,
                p->data.birth.year,
                p->data.GPA);
    }
}

static int SaveList(const char *filename, LIST l) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        return 0;
    }

    WriteFile(f, l);
    int ok = fclose(f) == 0;
    return ok;
}

static void InterchangeSortLL(LIST *l) { // Strategy 1: swap records without changing links.
    for (NODE *p = l->first; p != NULL; p = p->next) {
        for (NODE *q = p->next; q != NULL; q = q->next) {
            if (CompareGpaAsc(q->data, p->data) < 0) {
                SwapStudent(&p->data, &q->data);
            }
        }
    }
}

static void BubbleSortLL(LIST *l) { // Strategy 1: swap records in adjacent nodes.
    if (l->first == NULL) {
        return;
    }

    int swapped;
    do {
        swapped = 0;
        for (NODE *p = l->first; p->next != NULL; p = p->next) {
            if (CompareAgeAsc(p->next->data, p->data) < 0) {
                SwapStudent(&p->data, &p->next->data);
                swapped = 1;
            }
        }
    } while (swapped);
}

/* Detach and return the minimum node from the source list. */
static NODE *DetachMinNode(LIST *l, StudentCompare compare) {
    NODE *minPrevious = NULL;
    NODE *minNode = l->first;
    NODE *previous = l->first;

    for (NODE *p = l->first != NULL ? l->first->next : NULL;
         p != NULL;
         p = p->next) {
        if (compare(p->data, minNode->data) < 0) {
            minPrevious = previous;
            minNode = p;
        }
        previous = p;
    }

    if (minNode == NULL) {
        return NULL;
    }

    if (minPrevious != NULL) {
        minPrevious->next = minNode->next;
    } else {
        l->first = minNode->next;
    }
    if (l->last == minNode) {
        l->last = minPrevious;
    }

    minNode->next = NULL;
    --l->count;
    return minNode;
}

static void SelectionSortLL(LIST *l) { // Strategy 2: detach and relink the minimum node.
    LIST result;
    InitList(&result);

    while (l->first != NULL) {
        NODE *minimum = DetachMinNode(l, CompareAgeAsc);
        AppendNode(&result, minimum);
    }
    *l = result;
}

static void AppendRaw(NODE **head, NODE **tail, NODE *p) {
    p->next = NULL;
    if (*head == NULL) {
        *head = p;
        *tail = p;
    } else {
        (*tail)->next = p;
        *tail = p;
    }
}

static NODE *Concat3(NODE *a, NODE *b, NODE *c) {
    NODE *head = NULL;
    NODE *tail = NULL;
    NODE *parts[3] = {a, b, c};

    for (int i = 0; i < 3; ++i) {
        NODE *p = parts[i];
        while (p != NULL) {
            NODE *next = p->next;
            AppendRaw(&head, &tail, p);
            p = next;
        }
    }
    return head;
}

// Use the first node as the pivot, then partition into three sublists.
static NODE *QuickSortNodes(NODE *head, StudentCompare compare) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Student pivot = head->data;
    NODE *less = NULL;
    NODE *lessTail = NULL;
    NODE *equal = NULL;
    NODE *equalTail = NULL;
    NODE *greater = NULL;
    NODE *greaterTail = NULL;

    while (head != NULL) {
        NODE *next = head->next;
        int order = compare(head->data, pivot);
        if (order < 0) {
            AppendRaw(&less, &lessTail, head);
        } else if (order > 0) {
            AppendRaw(&greater, &greaterTail, head);
        } else {
            AppendRaw(&equal, &equalTail, head);
        }
        head = next;
    }

    less = QuickSortNodes(less, compare);
    greater = QuickSortNodes(greater, compare);
    return Concat3(less, equal, greater);
}

static void RefreshLastAndCount(LIST *l) {
    l->last = NULL;
    l->count = 0;
    for (NODE *p = l->first; p != NULL; p = p->next) {
        l->last = p;
        ++l->count;
    }
}

static void QuickSortLL(LIST *l) { // Strategy 2: partition and relink around the GPA pivot.
    l->first = QuickSortNodes(l->first, CompareGpaAsc);
    RefreshLastAndCount(l);
}

static void SplitHalf(NODE *source, NODE **left, NODE **right) {
    NODE *slow = source;
    NODE *fast = source->next;

    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    *left = source;
    *right = slow->next;
    slow->next = NULL;
}

static NODE *MergeSortedNodes(NODE *left, NODE *right, StudentCompare compare) {
    NODE *head = NULL;
    NODE *tail = NULL;

    while (left != NULL && right != NULL) {
        NODE *next;
        if (compare(left->data, right->data) <= 0) {
            next = left->next;
            AppendRaw(&head, &tail, left);
            left = next;
        } else {
            next = right->next;
            AppendRaw(&head, &tail, right);
            right = next;
        }
    }

    while (left != NULL) {
        NODE *next = left->next;
        AppendRaw(&head, &tail, left);
        left = next;
    }
    while (right != NULL) {
        NODE *next = right->next;
        AppendRaw(&head, &tail, right);
        right = next;
    }
    return head;
}

static NODE *MergeSortNodes(NODE *head, StudentCompare compare) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    NODE *left;
    NODE *right;
    SplitHalf(head, &left, &right);
    left = MergeSortNodes(left, compare);
    right = MergeSortNodes(right, compare);
    return MergeSortedNodes(left, right, compare);
}

static void MergeSortLL(LIST *l) { // Strategy 2: split and merge links by GPA.
    l->first = MergeSortNodes(l->first, CompareGpaAsc);
    RefreshLastAndCount(l);
}

static int IDDigitFromRight(const char *id, int positionFromRight) {
    int length = (int)strlen(id);
    int index = length - 1 - positionFromRight;
    return index < 0 ? 0 : id[index] - '0';
}

static void RadixSortLLByID(LIST *l) { // Advanced 2, strategy 2: LSD Radix Sort through links.
    int maximumLength = 0;
    for (NODE *p = l->first; p != NULL; p = p->next) {
        int length = (int)strlen(p->data.studentID);
        if (length > maximumLength) {
            maximumLength = length;
        }
    }

    for (int position = 0; position < maximumLength; ++position) {
        NODE *heads[10] = {NULL};
        NODE *tails[10] = {NULL};
        NODE *p = l->first;

        while (p != NULL) {
            NODE *next = p->next;
            int digit = IDDigitFromRight(p->data.studentID, position);
            AppendRaw(&heads[digit], &tails[digit], p);
            p = next;
        }

        InitList(l);
        for (int digit = 0; digit < 10; ++digit) {
            p = heads[digit];
            while (p != NULL) {
                NODE *next = p->next;
                AppendNode(l, p);
                p = next;
            }
        }
    }
}

static int IsNondecreasing(LIST l, StudentCompare compare) {
    for (NODE *p = l.first; p != NULL && p->next != NULL; p = p->next) {
        if (compare(p->data, p->next->data) > 0) {
            return 0;
        }
    }
    return 1;
}

static int RunSort(const char *title,
                   const char *outputFilename,
                   SortFunction sort,
                   StudentCompare compare) {
    LIST list;
    InitList(&list);

    if (!LoadList("data/data.txt", &list)) {
        printf("Unable to read data/data.txt or the file format is invalid.\n");
        return 0;
    }

    int inputCount = list.count;
    sort(&list);
    int isOrdered = IsNondecreasing(list, compare);
    int countPreserved = list.count == inputCount;
    int fileWritten = SaveList(outputFilename, list);

    printf("%-31s | %d records | order: %s | count: %s | %s\n",
           title,
           inputCount,
           isOrdered ? "PASS" : "FAIL",
           countPreserved ? "PASS" : "FAIL",
           fileWritten ? outputFilename : "FILE WRITE FAILED");

    ClearList(&list);
    return isOrdered && countPreserved && fileWritten;
}

int main(void) { // Run each sort, validate it, and write its result file.
    EnsureDirectory("outputs");

    printf("LAB 06 - SORTING LINKED LISTS\n");
    printf("Input data: data/data.txt\n\n");
    printf("ALGORITHM                        | VALIDATION\n");
    printf("--------------------------------------------------------------------------\n");

    int allPassed = 1;
    allPassed &= RunSort("Interchange Sort - GPA (data)",
                         "outputs/interchange_gpa.txt",
                         InterchangeSortLL,
                         CompareGpaAsc);
    allPassed &= RunSort("Bubble Sort - age (data)",
                         "outputs/bubble_age.txt",
                         BubbleSortLL,
                         CompareAgeAsc);
    allPassed &= RunSort("Selection Sort - age (link)",
                         "outputs/selection_age_link.txt",
                         SelectionSortLL,
                         CompareAgeAsc);
    allPassed &= RunSort("Quick Sort - GPA (link)",
                         "outputs/quick_gpa_link.txt",
                         QuickSortLL,
                         CompareGpaAsc);
    allPassed &= RunSort("Merge Sort - GPA (link)",
                         "outputs/merge_gpa_link.txt",
                         MergeSortLL,
                         CompareGpaAsc);
    allPassed &= RunSort("Radix Sort - student ID (link)",
                         "outputs/radix_id_link.txt",
                         RadixSortLLByID,
                         CompareIDAsc);

    LIST input;
    LIST quickResult;
    InitList(&input);
    InitList(&quickResult);

    if (LoadList("data/data.txt", &input) && LoadList("data/data.txt", &quickResult)) {
        QuickSortLL(&quickResult);
        printf("\nLIST LOADED FROM FILE:\n");
        PrintList(input);
        printf("\nQUICK SORT RESULT BY ASCENDING GPA:\n");
        PrintList(quickResult);
    } else {
        allPassed = 0;
    }

    ClearList(&input);
    ClearList(&quickResult);

    printf("\nFINAL RESULT: %s\n", allPassed ? "PASS" : "FAIL");
    return allPassed ? 0 : 1;
}
