#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#define MAX_STUDENTS 100

typedef struct {
    unsigned int day;
    unsigned int month;
    unsigned int year;
} Date;

typedef struct {
    Date birth;
    char studentID[11];
    char name[64];
    float gpa;
} Student;

static void ensure_dir(const char *path) {
#ifdef _WIN32
    _mkdir(path);
#else
    mkdir(path, 0777);
#endif
}

static int is_prime(int x) {
    if (x < 2) {
        return 0;
    }
    if (x == 2) {
        return 1;
    }
    if (x % 2 == 0) {
        return 0;
    }
    for (int d = 3; d * d <= x; d += 2) {
        if (x % d == 0) {
            return 0;
        }
    }
    return 1;
}

static void print_primes(const int a[], int n) {
    printf("Prime numbers: ");
    int found = 0;
    for (int i = 0; i < n; ++i) {
        if (is_prime(a[i])) {
            printf("%d ", a[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("(none)");
    }
    printf("\n");
}

static void longest_increasing_subarray(const int a[], int n, int *start, int *length) {
    int best_start = 0;
    int best_len = n > 0 ? 1 : 0;
    int cur_start = 0;
    int cur_len = n > 0 ? 1 : 0;

    for (int i = 1; i < n; ++i) {
        if (a[i] > a[i - 1]) {
            ++cur_len;
        } else {
            if (cur_len > best_len) {
                best_len = cur_len;
                best_start = cur_start;
            }
            cur_start = i;
            cur_len = 1;
        }
    }
    if (cur_len > best_len) {
        best_len = cur_len;
        best_start = cur_start;
    }

    *start = best_start;
    *length = best_len;
}

static int count_increasing_runs(const int a[], int n) {
    if (n <= 0) {
        return 0;
    }

    int runs = 1;
    for (int i = 1; i < n; ++i) {
        if (a[i] < a[i - 1]) {
            ++runs;
        }
    }
    return runs;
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

static void print_student(const Student *s) {
    printf("%-10s | %-18s | %02u/%02u/%04u | GPA %.2f\n",
           s->studentID, s->name, s->birth.day, s->birth.month, s->birth.year, s->gpa);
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
                        s.studentID, s.name,
                        &s.birth.day, &s.birth.month, &s.birth.year, &s.gpa);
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

static Student *find_earliest_birth(Student students[], int n) {
    if (n <= 0) {
        return NULL;
    }
    int pos = 0;
    for (int i = 1; i < n; ++i) {
        if (compare_date(students[i].birth, students[pos].birth) < 0) {
            pos = i;
        }
    }
    return &students[pos];
}

static void find_by_gpa(Student students[], int n, float target) {
    printf("Students with GPA %.2f:\n", target);
    int found = 0;
    for (int i = 0; i < n; ++i) {
        float diff = students[i].gpa - target;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff < 0.001f) {
            print_student(&students[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No match found.\n");
    }
}

static int compare_student_id_qsort(const void *pa, const void *pb) {
    const Student *a = (const Student *)pa;
    const Student *b = (const Student *)pb;
    return strcmp(a->studentID, b->studentID);
}

static int binary_search_id(Student students[], int n, const char *id) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = strcmp(students[mid].studentID, id);
        if (cmp == 0) {
            return mid;
        }
        if (cmp < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main(void) {
    ensure_dir("outputs");

    int a[] = {3, 4, 5, 1, 2, 8, 9, 10, 6, 7, 7, 11, 13};
    int n = (int)(sizeof(a) / sizeof(a[0]));
    int start = 0;
    int length = 0;

    printf("LAB 02 - SEARCH ALGORITHMS\n");
    print_primes(a, n);

    longest_increasing_subarray(a, n, &start, &length);
    printf("Longest contiguous increasing subsequence starts at index %d and has length %d: ",
           start, length);
    for (int i = start; i < start + length; ++i) {
        printf("%d ", a[i]);
    }
    printf("\n");

    printf("Number of increasing runs = %d\n", count_increasing_runs(a, n));

    Student students[MAX_STUDENTS];
    int student_count = 0;
    if (!read_students("data/input.txt", students, &student_count)) {
        printf("Could not read data/input.txt\n");
        return 1;
    }

    printf("\nStudent roster:\n");
    for (int i = 0; i < student_count; ++i) {
        print_student(&students[i]);
    }

    Student *earliest = find_earliest_birth(students, student_count);
    if (earliest) {
        printf("\nStudent with the earliest date of birth:\n");
        print_student(earliest);
    }

    printf("\n");
    find_by_gpa(students, student_count, 8.20f);

    qsort(students, (size_t)student_count, sizeof(Student), compare_student_id_qsort);
    const char *target_id = "10000006";
    int pos = binary_search_id(students, student_count, target_id);
    printf("\nBinary search for student ID %s:\n", target_id);
    if (pos >= 0) {
        print_student(&students[pos]);
    } else {
        printf("No match found.\n");
    }

    return 0;
}
