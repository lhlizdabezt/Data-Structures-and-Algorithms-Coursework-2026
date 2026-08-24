#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#define MAX_SIZE 1000
#define MAX_STUDENTS 100

typedef struct {
    unsigned int day;
    unsigned int month;
    unsigned int year;
} Date;

typedef struct {
    char id[11];
    char name[64];
    Date birth;
    float gpa;
} Student;

static void ensure_dir(const char *path) {
#ifdef _WIN32
    _mkdir(path);
#else
    mkdir(path, 0777);
#endif
}

static void swap_int(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

static void print_array(const int a[], int n) {
    for (int i = 0; i < n; ++i) {
        printf("%d%s", a[i], i + 1 == n ? "\n" : " ");
    }
}

static int readfile(int a[], int *n, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        return 0;
    }
    int count = 0;
    while (count < MAX_SIZE && fscanf(f, "%d", &a[count]) == 1) {
        ++count;
    }
    fclose(f);
    *n = count;
    return count > 0;
}

static int writefile(const int a[], int n, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        return 0;
    }
    for (int i = 0; i < n; ++i) {
        fprintf(f, "%d%s", a[i], i + 1 == n ? "\n" : " ");
    }
    fclose(f);
    return 1;
}

static void heapify(int arr[], int l, int r) {
    int largest = l;
    int left = 2 * l + 1;
    int right = 2 * l + 2;

    if (left <= r && arr[left] > arr[largest]) {
        largest = left;
    }
    if (right <= r && arr[right] > arr[largest]) {
        largest = right;
    }
    if (largest != l) {
        swap_int(&arr[l], &arr[largest]);
        heapify(arr, largest, r);
    }
}

static void buildHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify(arr, i, n - 1);
    }
}

static void heapSort(int arr[], int n) {
    buildHeap(arr, n);
    for (int r = n - 1; r > 0; --r) {
        swap_int(&arr[0], &arr[r]);
        heapify(arr, 0, r - 1);
    }
}

static void shellSort(int arr[], int n, const int h[], int k) {
    for (int gap_index = 0; gap_index < k; ++gap_index) {
        int gap = h[gap_index];
        for (int i = gap; i < n; ++i) {
            int x = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > x) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = x;
        }
    }
}

static void Distribute(int a[], int n, int *pb, int *pc, int k, int b[], int c[]) {
    int i = 0;
    int ib = 0;
    int ic = 0;

    while (i < n) {
        for (int t = 0; t < k && i < n; ++t) {
            b[ib++] = a[i++];
        }
        for (int t = 0; t < k && i < n; ++t) {
            c[ic++] = a[i++];
        }
    }
    *pb = ib;
    *pc = ic;
}

static void Merge(int a[], int nb, int nc, int k, int b[], int c[]) {
    int ia = 0;
    int ib = 0;
    int ic = 0;

    while (ib < nb || ic < nc) {
        int end_b = ib + k < nb ? ib + k : nb;
        int end_c = ic + k < nc ? ic + k : nc;
        int rb = ib;
        int rc = ic;

        while (rb < end_b && rc < end_c) {
            if (b[rb] <= c[rc]) {
                a[ia++] = b[rb++];
            } else {
                a[ia++] = c[rc++];
            }
        }
        while (rb < end_b) {
            a[ia++] = b[rb++];
        }
        while (rc < end_c) {
            a[ia++] = c[rc++];
        }
        ib = end_b;
        ic = end_c;
    }
}

static void MergeSort(int a[], int n) {
    int *b = (int *)malloc((size_t)n * sizeof(int));
    int *c = (int *)malloc((size_t)n * sizeof(int));
    if (!b || !c) {
        free(b);
        free(c);
        return;
    }

    for (int k = 1; k < n; k *= 2) {
        int nb = 0;
        int nc = 0;
        Distribute(a, n, &nb, &nc, k, b, c);
        Merge(a, nb, nc, k, b, c);
    }

    free(b);
    free(c);
}

static int max_value(const int a[], int n) {
    int maxv = a[0];
    for (int i = 1; i < n; ++i) {
        if (a[i] > maxv) {
            maxv = a[i];
        }
    }
    return maxv;
}

static void radixSort(int a[], int n) {
    int *output = (int *)malloc((size_t)n * sizeof(int));
    if (!output || n <= 0) {
        free(output);
        return;
    }

    int maxv = max_value(a, n);
    for (int exp = 1; maxv / exp > 0; exp *= 10) {
        int count[10] = {0};
        for (int i = 0; i < n; ++i) {
            ++count[(a[i] / exp) % 10];
        }
        for (int i = 1; i < 10; ++i) {
            count[i] += count[i - 1];
        }
        for (int i = n - 1; i >= 0; --i) {
            int digit = (a[i] / exp) % 10;
            output[--count[digit]] = a[i];
        }
        memcpy(a, output, (size_t)n * sizeof(int));
    }
    free(output);
}

static void print_increasing_runs(const int a[], int n) {
    printf("Increasing runs:\n");
    int start = 0;
    for (int i = 1; i <= n; ++i) {
        if (i == n || a[i] < a[i - 1]) {
            printf("  ");
            for (int j = start; j < i; ++j) {
                printf("%d%s", a[j], j + 1 == i ? "" : " ");
            }
            printf("\n");
            start = i;
        }
    }
}

static void merge_range(int a[], int temp[], int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;
    while (i <= mid && j <= right) {
        temp[k++] = a[i] <= a[j] ? a[i++] : a[j++];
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

static void naturalMergeSort(int a[], int n) {
    int *temp = (int *)malloc((size_t)n * sizeof(int));
    if (!temp) {
        return;
    }

    int merged;
    do {
        merged = 0;
        int i = 0;
        while (i < n) {
            int left = i;
            while (i + 1 < n && a[i] <= a[i + 1]) {
                ++i;
            }
            int mid = i;
            if (mid == n - 1) {
                break;
            }
            ++i;
            while (i + 1 < n && a[i] <= a[i + 1]) {
                ++i;
            }
            int right = i;
            merge_range(a, temp, left, mid, right);
            merged = 1;
            ++i;
        }
    } while (merged);

    free(temp);
}

static int read_students(const char *filename, Student students[], int *n) {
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
        int ok = fscanf(f, " %10[^;];%63[^;];%u/%u/%u;%f",
                        s.id, s.name, &s.birth.day, &s.birth.month, &s.birth.year, &s.gpa);
        if (ok != 6) {
            fclose(f);
            return 0;
        }
        students[i] = s;
    }
    fclose(f);
    *n = count;
    return 1;
}

static int write_students(const char *filename, const Student students[], int n) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        return 0;
    }
    fprintf(f, "%d\n", n);
    for (int i = 0; i < n; ++i) {
        fprintf(f, "%s;%s;%02u/%02u/%04u;%.2f\n",
                students[i].id, students[i].name,
                students[i].birth.day, students[i].birth.month, students[i].birth.year,
                students[i].gpa);
    }
    fclose(f);
    return 1;
}

static void swap_student(Student *a, Student *b) {
    Student t = *a;
    *a = *b;
    *b = t;
}

static void heapify_students_id(Student a[], int l, int r) {
    int largest = l;
    int left = 2 * l + 1;
    int right = 2 * l + 2;

    if (left <= r && strcmp(a[left].id, a[largest].id) > 0) {
        largest = left;
    }
    if (right <= r && strcmp(a[right].id, a[largest].id) > 0) {
        largest = right;
    }
    if (largest != l) {
        swap_student(&a[l], &a[largest]);
        heapify_students_id(a, largest, r);
    }
}

static void heapSortStudentsByIdDesc(Student a[], int n) {
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify_students_id(a, i, n - 1);
    }
    for (int r = n - 1; r > 0; --r) {
        swap_student(&a[0], &a[r]);
        heapify_students_id(a, 0, r - 1);
    }
    for (int i = 0; i < n / 2; ++i) {
        swap_student(&a[i], &a[n - 1 - i]);
    }
}

static void shellSortStudentsByGpa(Student a[], int n) {
    int gap = 1;
    while (gap < n / 3) {
        gap = 3 * gap + 1;
    }
    while (gap >= 1) {
        for (int i = gap; i < n; ++i) {
            Student x = a[i];
            int j = i;
            while (j >= gap && a[j - gap].gpa > x.gpa) {
                a[j] = a[j - gap];
                j -= gap;
            }
            a[j] = x;
        }
        gap /= 3;
    }
}

static void demo_array_sorts(void) {
    int original[MAX_SIZE];
    int work[MAX_SIZE];
    int n = 0;
    int gaps[] = {13, 4, 1};

    if (!readfile(original, &n, "data/input.txt")) {
        printf("Could not read data/input.txt\n");
        return;
    }

    printf("Original array: ");
    print_array(original, n);

    memcpy(work, original, (size_t)n * sizeof(int));
    heapSort(work, n);
    writefile(work, n, "outputs/heap.txt");

    memcpy(work, original, (size_t)n * sizeof(int));
    shellSort(work, n, gaps, 3);
    writefile(work, n, "outputs/shell.txt");

    memcpy(work, original, (size_t)n * sizeof(int));
    MergeSort(work, n);
    writefile(work, n, "outputs/merge.txt");

    memcpy(work, original, (size_t)n * sizeof(int));
    radixSort(work, n);
    writefile(work, n, "outputs/radix.txt");

    print_increasing_runs(original, n);

    memcpy(work, original, (size_t)n * sizeof(int));
    naturalMergeSort(work, n);
    writefile(work, n, "outputs/natural_merge.txt");

    printf("Sorted array results were written to outputs.\n");
}

static void demo_student_sorts(void) {
    Student students[MAX_STUDENTS];
    Student work[MAX_STUDENTS];
    int n = 0;

    if (!read_students("data/data.txt", students, &n)) {
        printf("Could not read data/data.txt\n");
        return;
    }

    memcpy(work, students, (size_t)n * sizeof(Student));
    heapSortStudentsByIdDesc(work, n);
    write_students("outputs/students_id_desc_heap.txt", work, n);

    memcpy(work, students, (size_t)n * sizeof(Student));
    shellSortStudentsByGpa(work, n);
    write_students("outputs/students_gpa_shell.txt", work, n);

    printf("Sorted student results were written to outputs.\n");
}

int main(void) {
    ensure_dir("outputs");
    printf("LAB 04 - ADVANCED SORTING ALGORITHMS\n\n");
    demo_array_sorts();
    demo_student_sorts();
    return 0;
}
