#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#define MAX_STUDENTS 200
#define SUBJECTS 5

typedef struct {
    char name[21];
    char id[11];
    float scores[SUBJECTS];
} Student;

typedef struct DNode {
    Student data;
    struct DNode *prev;
    struct DNode *next;
} DNode;

typedef struct {
    DNode *first;
    DNode *last;
    int count;
} DList;

static void ensure_dir(const char *path) {
#ifdef _WIN32
    _mkdir(path);
#else
    mkdir(path, 0777);
#endif
}

static float average(Student s) {
    float sum = 0.0f;
    for (int i = 0; i < SUBJECTS; ++i) {
        sum += s.scores[i];
    }
    return sum / SUBJECTS;
}

static void print_student(Student s) {
    printf("%-10s | %-20s | avg %.2f |", s.id, s.name, average(s));
    for (int i = 0; i < SUBJECTS; ++i) {
        printf(" %.1f", s.scores[i]);
    }
    printf("\n");
}

static int read_students(const char *filename, Student a[], int *n) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        return 0;
    }
    int count = 0;
    if (fscanf(f, "%d\n", &count) != 1 || count < 0 || count > MAX_STUDENTS) {
        fclose(f);
        return 0;
    }
    for (int i = 0; i < count; ++i) {
        Student s;
        int ok = fscanf(f, " %10[^;];%20[^;];%f %f %f %f %f",
                        s.id, s.name,
                        &s.scores[0], &s.scores[1], &s.scores[2],
                        &s.scores[3], &s.scores[4]);
        if (ok != 7) {
            fclose(f);
            return 0;
        }
        a[i] = s;
    }
    fclose(f);
    *n = count;
    return 1;
}

static int write_students(const char *filename, const Student a[], int n) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        return 0;
    }
    fprintf(f, "%d\n", n);
    for (int i = 0; i < n; ++i) {
        fprintf(f, "%s;%s;%.1f %.1f %.1f %.1f %.1f;avg=%.2f\n",
                a[i].id, a[i].name,
                a[i].scores[0], a[i].scores[1], a[i].scores[2],
                a[i].scores[3], a[i].scores[4], average(a[i]));
    }
    fclose(f);
    return 1;
}

static int find_student_by_id(Student a[], int n, const char *id) {
    for (int i = 0; i < n; ++i) {
        if (strcmp(a[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

static int update_name_by_id(Student a[], int n, const char *id, const char *new_name) {
    int pos = find_student_by_id(a, n, id);
    if (pos < 0) {
        return 0;
    }
    snprintf(a[pos].name, sizeof(a[pos].name), "%s", new_name);
    return 1;
}

static void swap_student(Student *a, Student *b) {
    Student t = *a;
    *a = *b;
    *b = t;
}

static int compare_avg(Student a, Student b) {
    float aa = average(a);
    float bb = average(b);
    if (aa < bb) {
        return -1;
    }
    if (aa > bb) {
        return 1;
    }
    return strcmp(a.id, b.id);
}

static void heapify_students(Student a[], int n, int root) {
    int largest = root;
    int left = 2 * root + 1;
    int right = 2 * root + 2;

    if (left < n && compare_avg(a[left], a[largest]) > 0) {
        largest = left;
    }
    if (right < n && compare_avg(a[right], a[largest]) > 0) {
        largest = right;
    }
    if (largest != root) {
        swap_student(&a[root], &a[largest]);
        heapify_students(a, n, largest);
    }
}

static void heap_sort_by_avg(Student a[], int n) {
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify_students(a, n, i);
    }
    for (int end = n - 1; end > 0; --end) {
        swap_student(&a[0], &a[end]);
        heapify_students(a, end, 0);
    }
}

static void merge_students(Student a[], Student temp[], int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;
    while (i <= mid && j <= right) {
        temp[k++] = compare_avg(a[i], a[j]) <= 0 ? a[i++] : a[j++];
    }
    while (i <= mid) {
        temp[k++] = a[i++];
    }
    while (j <= right) {
        temp[k++] = a[j++];
    }
    for (i = left; i <= right; ++i) {
        a[i] = temp[i];
    }
}

static void merge_sort_range(Student a[], Student temp[], int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    merge_sort_range(a, temp, left, mid);
    merge_sort_range(a, temp, mid + 1, right);
    merge_students(a, temp, left, mid, right);
}

static void merge_sort_by_avg(Student a[], int n) {
    Student *temp = (Student *)malloc((size_t)n * sizeof(Student));
    if (!temp) {
        return;
    }
    merge_sort_range(a, temp, 0, n - 1);
    free(temp);
}

static int id_digit(const char *id, int pos_from_right) {
    int len = (int)strlen(id);
    int pos = len - 1 - pos_from_right;
    if (pos < 0 || id[pos] < '0' || id[pos] > '9') {
        return 0;
    }
    return id[pos] - '0';
}

static void radix_sort_by_id(Student a[], int n) {
    Student *out = (Student *)malloc((size_t)n * sizeof(Student));
    if (!out) {
        return;
    }
    int max_len = 0;
    for (int i = 0; i < n; ++i) {
        int len = (int)strlen(a[i].id);
        if (len > max_len) {
            max_len = len;
        }
    }
    for (int pos = 0; pos < max_len; ++pos) {
        int count[10] = {0};
        for (int i = 0; i < n; ++i) {
            ++count[id_digit(a[i].id, pos)];
        }
        for (int i = 1; i < 10; ++i) {
            count[i] += count[i - 1];
        }
        for (int i = n - 1; i >= 0; --i) {
            int d = id_digit(a[i].id, pos);
            out[--count[d]] = a[i];
        }
        memcpy(a, out, (size_t)n * sizeof(Student));
    }
    free(out);
}

static int create_random_file(const char *filename, int n) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        return 0;
    }
    srand(1);
    for (int i = 0; i < n; ++i) {
        fprintf(f, "%d%s", rand() % 100000, (i + 1) % 20 == 0 ? "\n" : " ");
    }
    fclose(f);
    return 1;
}

static int read_int_file(const char *filename, int **out, int *n) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        return 0;
    }
    int capacity = 1024;
    int count = 0;
    int *a = (int *)malloc((size_t)capacity * sizeof(int));
    if (!a) {
        fclose(f);
        return 0;
    }
    while (1) {
        int x;
        if (fscanf(f, "%d", &x) != 1) {
            break;
        }
        if (count == capacity) {
            capacity *= 2;
            int *tmp = (int *)realloc(a, (size_t)capacity * sizeof(int));
            if (!tmp) {
                free(a);
                fclose(f);
                return 0;
            }
            a = tmp;
        }
        a[count++] = x;
    }
    fclose(f);
    *out = a;
    *n = count;
    return 1;
}

static int write_int_file(const char *filename, const int a[], int n) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        return 0;
    }
    for (int i = 0; i < n; ++i) {
        fprintf(f, "%d%s", a[i], (i + 1) % 20 == 0 ? "\n" : " ");
    }
    fclose(f);
    return 1;
}

static void shell_sort_int(int a[], int n) {
    int gap = 1;
    while (gap < n / 3) {
        gap = 3 * gap + 1;
    }
    while (gap >= 1) {
        for (int i = gap; i < n; ++i) {
            int x = a[i];
            int j = i;
            while (j >= gap && a[j - gap] > x) {
                a[j] = a[j - gap];
                j -= gap;
            }
            a[j] = x;
        }
        gap /= 3;
    }
}

static void InitDList(DList *l) {
    l->first = NULL;
    l->last = NULL;
    l->count = 0;
}

static DNode *NewDNode(Student s) {
    DNode *p = (DNode *)malloc(sizeof(DNode));
    if (!p) {
        return NULL;
    }
    p->data = s;
    p->prev = NULL;
    p->next = NULL;
    return p;
}

static void AddHead(DList *l, Student s) {
    DNode *p = NewDNode(s);
    if (!p) {
        return;
    }
    p->next = l->first;
    if (l->first) {
        l->first->prev = p;
    } else {
        l->last = p;
    }
    l->first = p;
    ++l->count;
}

static void AddTail(DList *l, Student s) {
    DNode *p = NewDNode(s);
    if (!p) {
        return;
    }
    p->prev = l->last;
    if (l->last) {
        l->last->next = p;
    } else {
        l->first = p;
    }
    l->last = p;
    ++l->count;
}

static int DeleteHead(DList *l) {
    if (!l->first) {
        return 0;
    }
    DNode *p = l->first;
    l->first = p->next;
    if (l->first) {
        l->first->prev = NULL;
    } else {
        l->last = NULL;
    }
    free(p);
    --l->count;
    return 1;
}

static int DeleteTail(DList *l) {
    if (!l->last) {
        return 0;
    }
    DNode *p = l->last;
    l->last = p->prev;
    if (l->last) {
        l->last->next = NULL;
    } else {
        l->first = NULL;
    }
    free(p);
    --l->count;
    return 1;
}

static DNode *FindInList(DList l, const char *id) {
    for (DNode *p = l.first; p != NULL; p = p->next) {
        if (strcmp(p->data.id, id) == 0) {
            return p;
        }
    }
    return NULL;
}

static void ClearDList(DList *l) {
    while (DeleteHead(l)) {
    }
}

static void BuildListFromArray(DList *l, const Student a[], int n) {
    InitDList(l);
    for (int i = 0; i < n; ++i) {
        AddTail(l, a[i]);
    }
}

static int WriteList(const char *filename, DList l) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        return 0;
    }
    fprintf(f, "%d\n", l.count);
    for (DNode *p = l.first; p != NULL; p = p->next) {
        fprintf(f, "%s;%s;avg=%.2f\n", p->data.id, p->data.name, average(p->data));
    }
    fclose(f);
    return 1;
}

static DNode *partition_nodes(DNode *low, DNode *high) {
    float pivot = average(high->data);
    DNode *i = low->prev;

    for (DNode *j = low; j != high; j = j->next) {
        if (average(j->data) <= pivot) {
            i = (i == NULL) ? low : i->next;
            swap_student(&i->data, &j->data);
        }
    }
    i = (i == NULL) ? low : i->next;
    swap_student(&i->data, &high->data);
    return i;
}

static void quick_sort_list_range(DNode *low, DNode *high) {
    if (high != NULL && low != high && low != high->next) {
        DNode *p = partition_nodes(low, high);
        quick_sort_list_range(low, p->prev);
        quick_sort_list_range(p->next, high);
    }
}

static void QuickSortDList(DList *l) {
    quick_sort_list_range(l->first, l->last);
}

static DNode *split_dlist(DNode *head) {
    DNode *fast = head;
    DNode *slow = head;
    while (fast->next && fast->next->next) {
        fast = fast->next->next;
        slow = slow->next;
    }
    DNode *second = slow->next;
    slow->next = NULL;
    if (second) {
        second->prev = NULL;
    }
    return second;
}

static DNode *merge_dnodes(DNode *a, DNode *b) {
    if (!a) {
        return b;
    }
    if (!b) {
        return a;
    }
    if (compare_avg(a->data, b->data) <= 0) {
        a->next = merge_dnodes(a->next, b);
        if (a->next) {
            a->next->prev = a;
        }
        a->prev = NULL;
        return a;
    }
    b->next = merge_dnodes(a, b->next);
    if (b->next) {
        b->next->prev = b;
    }
    b->prev = NULL;
    return b;
}

static DNode *merge_sort_dnodes(DNode *head) {
    if (!head || !head->next) {
        return head;
    }
    DNode *second = split_dlist(head);
    head = merge_sort_dnodes(head);
    second = merge_sort_dnodes(second);
    return merge_dnodes(head, second);
}

static void RefreshList(DList *l) {
    l->last = NULL;
    l->count = 0;
    for (DNode *p = l->first; p != NULL; p = p->next) {
        l->last = p;
        ++l->count;
    }
}

static void MergeSortDList(DList *l) {
    l->first = merge_sort_dnodes(l->first);
    RefreshList(l);
}

static void insert_sorted_node(DNode **head, DNode *node) {
    node->prev = NULL;
    node->next = NULL;
    if (*head == NULL || compare_avg(node->data, (*head)->data) < 0) {
        node->next = *head;
        if (*head) {
            (*head)->prev = node;
        }
        *head = node;
        return;
    }
    DNode *p = *head;
    while (p->next && compare_avg(p->next->data, node->data) <= 0) {
        p = p->next;
    }
    node->next = p->next;
    if (node->next) {
        node->next->prev = node;
    }
    p->next = node;
    node->prev = p;
}

static void InsertionSortDList(DList *l) {
    DNode *sorted = NULL;
    DNode *p = l->first;
    while (p) {
        DNode *next = p->next;
        insert_sorted_node(&sorted, p);
        p = next;
    }
    l->first = sorted;
    RefreshList(l);
}

static void demo_array_tasks(Student students[], int n) {
    Student work[MAX_STUDENTS];

    printf("Original student roster:\n");
    for (int i = 0; i < n; ++i) {
        print_student(students[i]);
    }

    const char *target = "10000006";
    int pos = find_student_by_id(students, n, target);
    printf("\nSearch for student ID %s: %s\n",
           target, pos >= 0 ? students[pos].name : "not found");
    update_name_by_id(students, n, target, "Updated Student");
    write_students("outputs/students_updated.txt", students, n);

    memcpy(work, students, (size_t)n * sizeof(Student));
    heap_sort_by_avg(work, n);
    write_students("outputs/students_heap_avg.txt", work, n);

    memcpy(work, students, (size_t)n * sizeof(Student));
    merge_sort_by_avg(work, n);
    write_students("outputs/students_merge_avg.txt", work, n);

    memcpy(work, students, (size_t)n * sizeof(Student));
    radix_sort_by_id(work, n);
    write_students("outputs/students_radix_id.txt", work, n);
}

static void demo_file_shell_sort(void) {
    int *a = NULL;
    int n = 0;
    create_random_file("outputs/random_10000.txt", 10000);
    if (read_int_file("outputs/random_10000.txt", &a, &n)) {
        shell_sort_int(a, n);
        write_int_file("outputs/random_10000_sorted.txt", a, n);
        printf("Generated and sorted %d integers with Shell Sort.\n", n);
    }
    free(a);
}

static void demo_dlist_tasks(Student students[], int n) {
    DList l;
    BuildListFromArray(&l, students, n);

    AddHead(&l, students[0]);
    DeleteTail(&l);
    DNode *found = FindInList(l, "10000004");
    printf("Search the doubly linked list for student ID 10000004: %s\n",
           found ? found->data.name : "not found");
    QuickSortDList(&l);
    WriteList("outputs/dlist_quick_avg.txt", l);
    ClearDList(&l);

    BuildListFromArray(&l, students, n);
    AddTail(&l, students[0]);
    DeleteHead(&l);
    MergeSortDList(&l);
    WriteList("outputs/dlist_merge_avg.txt", l);
    ClearDList(&l);

    BuildListFromArray(&l, students, n);
    AddHead(&l, students[0]);
    DeleteTail(&l);
    InsertionSortDList(&l);
    WriteList("outputs/dlist_insertion_avg.txt", l);
    ClearDList(&l);
}

int main(void) {
    ensure_dir("outputs");
    printf("LAB 09 - COMPREHENSIVE REVIEW\n\n");

    Student students[MAX_STUDENTS];
    int n = 0;
    if (!read_students("data/students.txt", students, &n)) {
        printf("Could not read data/students.txt\n");
        return 1;
    }

    demo_array_tasks(students, n);
    demo_file_shell_sort();
    demo_dlist_tasks(students, n);

    printf("Results were written to outputs; theory answers are in ly_thuyet.md.\n");
    return 0;
}
