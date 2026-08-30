#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    unsigned int day;
    unsigned int month;
    unsigned int year;
} Date;

typedef struct {
    Date birth;
    char student_id[11];
    char full_name[MAX_NAME_LENGTH + 1];
    float gpa;
} Student;

int count_runs(const int a[], int n) {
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

int is_valid_student_id(const char student_id[]) {
    size_t length = strlen(student_id);
    if (length == 0 || length > 10) {
        return 0;
    }
    for (size_t i = 0; i < length; ++i) {
        if (!isdigit((unsigned char)student_id[i])) {
            return 0;
        }
    }
    return 1;
}

int is_valid_date(Date date) {
    static const unsigned int days_in_month[] = {
        0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };

    if (date.year == 0 || date.month < 1 || date.month > 12 || date.day < 1) {
        return 0;
    }

    unsigned int limit = days_in_month[date.month];
    int leap = (date.year % 400 == 0) ||
               (date.year % 4 == 0 && date.year % 100 != 0);
    if (date.month == 2 && leap) {
        limit = 29;
    }
    return date.day <= limit;
}

int read_students(const char filename[], Student students[], int capacity) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    char line[256];
    int count = 0;
    int line_number = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        ++line_number;
        if (line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        if (count >= capacity) {
            fprintf(stderr, "Vuot qua gioi han %d sinh vien.\n", capacity);
            fclose(file);
            return -1;
        }

        Student current;
        int fields = sscanf(
            line,
            "%u/%u/%u;%10[^;];%20[^;];%f",
            &current.birth.day,
            &current.birth.month,
            &current.birth.year,
            current.student_id,
            current.full_name,
            &current.gpa
        );

        if (fields != 6) {
            fprintf(stderr, "Dong %d khong du 6 truong du lieu.\n", line_number);
            fclose(file);
            return -1;
        }
        if (!is_valid_date(current.birth)) {
            fprintf(stderr, "Ngay sinh khong hop le tai dong %d.\n", line_number);
            fclose(file);
            return -1;
        }
        if (!is_valid_student_id(current.student_id)) {
            fprintf(stderr, "MSSV khong hop le tai dong %d: [%s].\n",
                    line_number, current.student_id);
            fclose(file);
            return -1;
        }
        students[count++] = current;
    }

    fclose(file);
    return count;
}

int compare_date(Date left, Date right) {
    if (left.year != right.year) {
        return left.year < right.year ? -1 : 1;
    }
    if (left.month != right.month) {
        return left.month < right.month ? -1 : 1;
    }
    if (left.day != right.day) {
        return left.day < right.day ? -1 : 1;
    }
    return 0;
}

int find_earliest_birth(const Student students[], int n) {
    if (n <= 0) {
        return -1;
    }

    int min_index = 0;
    for (int i = 1; i < n; ++i) {
        if (compare_date(students[i].birth, students[min_index].birth) < 0) {
            min_index = i;
        }
    }
    return min_index;
}

void find_students_by_gpa(const Student students[], int n, float target) {
    int found = 0;
    const float epsilon = 0.001f;

    for (int i = 0; i < n; ++i) {
        float difference = students[i].gpa - target;
        if (difference < 0) {
            difference = -difference;
        }
        if (difference < epsilon) {
            printf("%02u/%02u/%04u | %s | %-20s | %.2f\n",
                   students[i].birth.day,
                   students[i].birth.month,
                   students[i].birth.year,
                   students[i].student_id,
                   students[i].full_name,
                   students[i].gpa);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay.\n");
    }
}

void insertion_sort_by_student_id(Student students[], int n) {
    for (int i = 1; i < n; ++i) {
        Student key = students[i];
        int j = i - 1;

        while (j >= 0 && strcmp(students[j].student_id, key.student_id) > 0) {
            students[j + 1] = students[j];
            --j;
        }
        students[j + 1] = key;
    }
}

int binary_search_student_id(const Student students[], int n, const char target[]) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int middle = left + (right - left) / 2;
        int order = strcmp(students[middle].student_id, target);

        if (order == 0) {
            return middle;
        }
        if (order < 0) {
            left = middle + 1;
        } else {
            right = middle - 1;
        }
    }
    return -1;
}

void print_student(const Student *student) {
    printf("%02u/%02u/%04u | %s | %-20s | %.2f\n",
           student->birth.day,
           student->birth.month,
           student->birth.year,
           student->student_id,
           student->full_name,
           student->gpa);
}

int main(void) {
    int values[] = {3, 4, 5, 1, 2, 8, 9, 10, 6, 7, 7, 11, 13};
    int value_count = (int)(sizeof(values) / sizeof(values[0]));
    printf("BAI TAP BAT BUOC SO 3\n");
    printf("So duong chay = %d\n\n", count_runs(values, value_count));

    Student students[MAX_STUDENTS];
    int student_count = read_students("data/input.txt", students, MAX_STUDENTS);
    if (student_count < 0) {
        printf("Khong doc duoc input.txt.\n");
        return 1;
    }

    printf("BAI TAP NANG CAO\n");
    printf("Da doc %d sinh vien tu input.txt.\n", student_count);

    int earliest = find_earliest_birth(students, student_count);
    printf("\nSinh vien co ngay sinh nho nhat:\n");
    if (earliest >= 0) {
        print_student(&students[earliest]);
    }

    float target_gpa;
    printf("\nNhap diem trung binh can tim: ");
    if (scanf("%f", &target_gpa) != 1) {
        printf("Diem nhap khong hop le.\n");
        return 1;
    }
    find_students_by_gpa(students, student_count, target_gpa);

    insertion_sort_by_student_id(students, student_count);
    char target_id[11];
    printf("\nNhap MSSV can tim: ");
    if (scanf("%10s", target_id) != 1 || !is_valid_student_id(target_id)) {
        printf("MSSV nhap khong hop le.\n");
        return 1;
    }

    int position = binary_search_student_id(students, student_count, target_id);
    if (position >= 0) {
        printf("Tim thay bang tim kiem nhi phan:\n");
        print_student(&students[position]);
    } else {
        printf("Khong tim thay MSSV %s.\n", target_id);
    }

    return 0;
}
