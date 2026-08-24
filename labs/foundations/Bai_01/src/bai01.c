#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

static void ensure_dir(const char *path) {
#ifdef _WIN32
    _mkdir(path);
#else
    mkdir(path, 0777);
#endif
}

static void swap_int(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

static void print_int_array(const int *a, int n) {
    for (int i = 0; i < n; ++i) {
        printf("%d%s", a[i], i + 1 == n ? "\n" : " ");
    }
}

static int read_int_file(const char *filename, int **out, int *n) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        return 0;
    }

    int capacity = 16;
    int count = 0;
    int *a = (int *)malloc((size_t)capacity * sizeof(int));
    if (!a) {
        fclose(f);
        return 0;
    }

    while (1) {
        int x;
        int ok = fscanf(f, "%d", &x);
        if (ok != 1) {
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

static int write_int_file(const char *filename, const int *a, int n) {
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

static void quick_sort_int(int *left, int *right) {
    if (!left || !right || left >= right) {
        return;
    }

    int *i = left;
    int *j = right;
    int pivot = *(left + (right - left) / 2);

    while (i <= j) {
        while (*i < pivot) {
            ++i;
        }
        while (*j > pivot) {
            --j;
        }
        if (i <= j) {
            swap_int(i, j);
            ++i;
            --j;
        }
    }

    if (left < j) {
        quick_sort_int(left, j);
    }
    if (i < right) {
        quick_sort_int(i, right);
    }
}

static char *duplicate_string(const char *s) {
    size_t len = strlen(s);
    char *copy = (char *)malloc(len + 1);
    if (!copy) {
        return NULL;
    }
    memcpy(copy, s, len + 1);
    return copy;
}

static void trim_newline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[--n] = '\0';
    }
}

static int read_string_file(const char *filename, char ***out, int *n) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        return 0;
    }

    int capacity = 8;
    int count = 0;
    char **items = (char **)malloc((size_t)capacity * sizeof(char *));
    char buffer[256];
    if (!items) {
        fclose(f);
        return 0;
    }

    while (fgets(buffer, sizeof(buffer), f)) {
        trim_newline(buffer);
        if (buffer[0] == '\0') {
            continue;
        }
        if (count == capacity) {
            capacity *= 2;
            char **tmp = (char **)realloc(items, (size_t)capacity * sizeof(char *));
            if (!tmp) {
                for (int i = 0; i < count; ++i) {
                    free(items[i]);
                }
                free(items);
                fclose(f);
                return 0;
            }
            items = tmp;
        }
        items[count] = duplicate_string(buffer);
        if (!items[count]) {
            for (int i = 0; i < count; ++i) {
                free(items[i]);
            }
            free(items);
            fclose(f);
            return 0;
        }
        ++count;
    }

    fclose(f);
    *out = items;
    *n = count;
    return 1;
}

static void free_strings(char **items, int n) {
    for (int i = 0; i < n; ++i) {
        free(items[i]);
    }
    free(items);
}

static void print_strings(char **items, int n) {
    for (int i = 0; i < n; ++i) {
        printf("%s%s", items[i], i + 1 == n ? "\n" : " | ");
    }
}

static int write_string_file(const char *filename, char **items, int n) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        return 0;
    }
    for (int i = 0; i < n; ++i) {
        fprintf(f, "%s\n", items[i]);
    }
    fclose(f);
    return 1;
}

static void sort_strings_lexicographic(char **items, int n) {
    for (int i = 0; i < n - 1; ++i) {
        int min_index = i;
        for (int j = i + 1; j < n; ++j) {
            if (strcmp(items[j], items[min_index]) < 0) {
                min_index = j;
            }
        }
        if (min_index != i) {
            char *tmp = items[i];
            items[i] = items[min_index];
            items[min_index] = tmp;
        }
    }
}

static long long recursive_sum_1_to_n(int n) {
    if (n <= 0) {
        return 0;
    }
    return n + recursive_sum_1_to_n(n - 1);
}

static long long fibonacci(int n) {
    if (n <= 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

static long long recursive_array_sum(const int *a, int n) {
    if (n <= 0) {
        return 0;
    }
    return a[0] + recursive_array_sum(a + 1, n - 1);
}

static int recursive_strlen_c(const char *s) {
    if (*s == '\0') {
        return 0;
    }
    return 1 + recursive_strlen_c(s + 1);
}

static void reverse_recursive(char *left, char *right) {
    if (!left || !right || left >= right) {
        return;
    }
    char tmp = *left;
    *left = *right;
    *right = tmp;
    reverse_recursive(left + 1, right - 1);
}

static int diagonal_sum_recursive(int n, int matrix[n][n], int i) {
    if (i == n) {
        return 0;
    }
    return matrix[i][i] + diagonal_sum_recursive(n, matrix, i + 1);
}

static int matrix_max_recursive(int rows, int cols, int matrix[rows][cols], int index) {
    if (index == rows * cols - 1) {
        return matrix[index / cols][index % cols];
    }
    int current = matrix[index / cols][index % cols];
    int rest = matrix_max_recursive(rows, cols, matrix, index + 1);
    return current > rest ? current : rest;
}

static void demo_numbers_file(void) {
    int *a = NULL;
    int n = 0;

    printf("\n[1] Integer file I/O and pointer operations\n");
    if (!read_int_file("data/numbers.txt", &a, &n) || n == 0) {
        printf("Could not read data/numbers.txt\n");
        free(a);
        return;
    }

    printf("Original array: ");
    print_int_array(a, n);
    quick_sort_int(a, a + n - 1);
    printf("Sorted array: ");
    print_int_array(a, n);
    write_int_file("outputs/numbers_sorted.txt", a, n);
    free(a);
}

static void demo_strings_highlight(void) {
    char **items = NULL;
    int n = 0;

    printf("\n[2 - focus] String file I/O and sorting with a pointer array\n");
    if (!read_string_file("data/strings.txt", &items, &n) || n == 0) {
        printf("Could not read data/strings.txt\n");
        free_strings(items, n);
        return;
    }

    printf("Original list: ");
    print_strings(items, n);
    sort_strings_lexicographic(items, n);
    printf("Lexicographically sorted list: ");
    print_strings(items, n);
    write_string_file("outputs/strings_sorted.txt", items, n);
    free_strings(items, n);
}

static void demo_recursion_and_arrays(void) {
    int a[] = {9, 4, 8, 1, 3, 7};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    printf("\n[3] Recursive sum from 1 to n and Fibonacci sequence\n");
    printf("Sum from 1 to 10 = %lld\n", recursive_sum_1_to_n(10));
    printf("Fibonacci(10) = %lld\n", fibonacci(10));

    printf("\n[4] Recursive array sum and pointer-based Quick Sort\n");
    printf("Array sum = %lld\n", recursive_array_sum(a, n));
    quick_sort_int(a, a + n - 1);
    printf("Array after Quick Sort: ");
    print_int_array(a, n);
}

static void demo_string_recursion_highlight(void) {
    char s[] = "data-structure";
    int len = recursive_strlen_c(s);

    printf("\n[5 - focus] Strings, pointers, and recursion\n");
    printf("Original string: %s\n", s);
    printf("Recursive length = %d\n", len);
    if (len > 0) {
        reverse_recursive(s, s + len - 1);
    }
    printf("Reversed string = %s\n", s);
}

static void demo_matrix(void) {
    int matrix[3][3] = {
        {4, 1, 9},
        {2, 8, 3},
        {7, 5, 6}
    };

    printf("\n[6] Square matrix and recursion\n");
    printf("Main-diagonal sum = %d\n", diagonal_sum_recursive(3, matrix, 0));
    printf("Maximum element = %d\n", matrix_max_recursive(3, 3, matrix, 0));
}

int main(void) {
    ensure_dir("outputs");

    printf("LAB 01 - PROGRAMMING TECHNIQUES REVIEW\n");
    demo_numbers_file();
    demo_strings_highlight();
    demo_recursion_and_arrays();
    demo_string_recursion_highlight();
    demo_matrix();

    printf("\nResults were written to the outputs directory.\n");
    return 0;
}
