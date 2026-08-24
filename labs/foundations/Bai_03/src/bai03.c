#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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
    float gpa;
    Date birth;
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

static void interchangesort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (a[j] < a[i]) {
                swap_int(&a[i], &a[j]);
            }
        }
    }
}

static void selectionsort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int min_index = i;
        for (int j = i + 1; j < n; ++j) {
            if (a[j] < a[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            swap_int(&a[i], &a[min_index]);
        }
    }
}

static long long selectionsort_count(int a[], int n, int ascending) {
    long long comparisons = 0;
    for (int i = 0; i < n - 1; ++i) {
        int selected = i;
        for (int j = i + 1; j < n; ++j) {
            ++comparisons;
            if ((ascending && a[j] < a[selected]) || (!ascending && a[j] > a[selected])) {
                selected = j;
            }
        }
        if (selected != i) {
            swap_int(&a[i], &a[selected]);
        }
    }
    return comparisons;
}

static void insertsort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int x = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > x) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = x;
    }
}

static void insertsort_desc(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int x = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] < x) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = x;
    }
}

static void bubblesort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int swapped = 0;
        for (int j = n - 1; j > i; --j) {
            if (a[j] < a[j - 1]) {
                swap_int(&a[j], &a[j - 1]);
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

static void quicksort_range(int a[], int left, int right) {
    int i = left;
    int j = right;
    int pivot = a[left + (right - left) / 2];

    while (i <= j) {
        while (a[i] < pivot) {
            ++i;
        }
        while (a[j] > pivot) {
            --j;
        }
        if (i <= j) {
            swap_int(&a[i], &a[j]);
            ++i;
            --j;
        }
    }
    if (left < j) {
        quicksort_range(a, left, j);
    }
    if (i < right) {
        quicksort_range(a, i, right);
    }
}

static void quicksort(int a[], int n) {
    if (n > 1) {
        quicksort_range(a, 0, n - 1);
    }
}

static int compare_date(Date a, Date b) {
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

static void print_students(const Student students[], int n) {
    for (int i = 0; i < n; ++i) {
        printf("%-10s | %-18s | %02u/%02u/%04u | %.2f\n",
               students[i].id, students[i].name,
               students[i].birth.day, students[i].birth.month, students[i].birth.year,
               students[i].gpa);
    }
}

static void swap_student(Student *a, Student *b) {
    Student t = *a;
    *a = *b;
    *b = t;
}

static void bubble_sort_students_by_gpa(Student students[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        for (int j = n - 1; j > i; --j) {
            if (students[j].gpa < students[j - 1].gpa) {
                swap_student(&students[j], &students[j - 1]);
            }
        }
    }
}

static void quick_sort_students_by_birth(Student students[], int left, int right) {
    int i = left;
    int j = right;
    Date pivot = students[left + (right - left) / 2].birth;

    while (i <= j) {
        while (compare_date(students[i].birth, pivot) < 0) {
            ++i;
        }
        while (compare_date(students[j].birth, pivot) > 0) {
            --j;
        }
        if (i <= j) {
            swap_student(&students[i], &students[j]);
            ++i;
            --j;
        }
    }
    if (left < j) {
        quick_sort_students_by_birth(students, left, j);
    }
    if (i < right) {
        quick_sort_students_by_birth(students, i, right);
    }
}

static void sort_students_by_id(Student students[], int n) {
    for (int i = 1; i < n; ++i) {
        Student x = students[i];
        int j = i - 1;
        while (j >= 0 && strcmp(students[j].id, x.id) > 0) {
            students[j + 1] = students[j];
            --j;
        }
        students[j + 1] = x;
    }
}

static void sort_students_by_name(Student students[], int n) {
    for (int i = 1; i < n; ++i) {
        Student x = students[i];
        int j = i - 1;
        while (j >= 0 && strcmp(students[j].name, x.name) > 0) {
            students[j + 1] = students[j];
            --j;
        }
        students[j + 1] = x;
    }
}

static void demo_array_sorts(void) {
    int original[MAX_SIZE];
    int n = 0;
    int work[MAX_SIZE];

    if (!readfile(original, &n, "data/input.txt")) {
        printf("Could not read data/input.txt\n");
        return;
    }

    printf("Original array: ");
    print_array(original, n);

    memcpy(work, original, (size_t)n * sizeof(int));
    interchangesort(work, n);
    writefile(work, n, "outputs/interchange.txt");

    memcpy(work, original, (size_t)n * sizeof(int));
    selectionsort(work, n);
    writefile(work, n, "outputs/selection.txt");

    memcpy(work, original, (size_t)n * sizeof(int));
    insertsort(work, n);
    writefile(work, n, "outputs/insertion.txt");

    memcpy(work, original, (size_t)n * sizeof(int));
    bubblesort(work, n);
    writefile(work, n, "outputs/bubble.txt");

    memcpy(work, original, (size_t)n * sizeof(int));
    quicksort(work, n);
    writefile(work, n, "outputs/quick.txt");

    printf("Five sorted array results were written to outputs.\n");

    memcpy(work, original, (size_t)n * sizeof(int));
    long long asc_cmp = selectionsort_count(work, n, 1);
    printf("Ascending Selection Sort: %lld comparisons\n", asc_cmp);

    memcpy(work, original, (size_t)n * sizeof(int));
    long long desc_cmp = selectionsort_count(work, n, 0);
    printf("Descending Selection Sort: %lld comparisons\n", desc_cmp);

    memcpy(work, original, (size_t)n * sizeof(int));
    clock_t start = clock();
    insertsort(work, n);
    clock_t end = clock();
    printf("Ascending Insertion Sort took %.6f seconds\n",
           (double)(end - start) / CLOCKS_PER_SEC);

    memcpy(work, original, (size_t)n * sizeof(int));
    start = clock();
    insertsort_desc(work, n);
    end = clock();
    printf("Descending Insertion Sort took %.6f seconds\n",
           (double)(end - start) / CLOCKS_PER_SEC);
}

static void demo_student_sorts(void) {
    Student students[MAX_STUDENTS];
    Student work[MAX_STUDENTS];
    int n = 0;

    if (!read_students("data/data.txt", students, &n)) {
        printf("Could not read data/data.txt\n");
        return;
    }

    printf("\nOriginal student roster:\n");
    print_students(students, n);

    memcpy(work, students, (size_t)n * sizeof(Student));
    bubble_sort_students_by_gpa(work, n);
    write_students("outputs/students_by_gpa.txt", work, n);

    memcpy(work, students, (size_t)n * sizeof(Student));
    quick_sort_students_by_birth(work, 0, n - 1);
    write_students("outputs/students_by_birth.txt", work, n);

    memcpy(work, students, (size_t)n * sizeof(Student));
    sort_students_by_id(work, n);
    write_students("outputs/students_by_id.txt", work, n);

    memcpy(work, students, (size_t)n * sizeof(Student));
    sort_students_by_name(work, n);
    write_students("outputs/students_by_name.txt", work, n);

    printf("Sorted student files were written to outputs.\n");
}

int main(void) {
    ensure_dir("outputs");
    printf("LAB 03 - ELEMENTARY SORTING ALGORITHMS\n\n");
    demo_array_sorts();
    demo_student_sorts();
    return 0;
}
