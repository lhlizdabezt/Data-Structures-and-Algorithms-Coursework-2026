#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

typedef struct {
    unsigned char day;
    unsigned char month;
    unsigned int year;
} Birth;

typedef struct {
    char name[50];
    Birth birth;
    char studentID[11];
    float GPA;
} Student;

typedef struct NODE {
    Student data;
    struct NODE *link;
} NODE;

typedef struct {
    NODE *first;
    NODE *last;
} LIST;

typedef struct DNODE {
    Student data;
    struct DNODE *prev;
    struct DNODE *next;
} DNODE;

typedef struct {
    DNODE *first;
    DNODE *last;
} DLIST;

static void ensure_dir(const char *path) {
#ifdef _WIN32
    _mkdir(path);
#else
    mkdir(path, 0777);
#endif
}

static Student make_student(const char *id, const char *name, unsigned day,
                            unsigned month, unsigned year, float gpa) {
    Student s;
    snprintf(s.studentID, sizeof(s.studentID), "%s", id);
    snprintf(s.name, sizeof(s.name), "%s", name);
    s.birth.day = (unsigned char)day;
    s.birth.month = (unsigned char)month;
    s.birth.year = year;
    s.GPA = gpa;
    return s;
}

static void print_student(Student s) {
    printf("%-10s | %-18s | %02u/%02u/%04u | GPA %.2f\n",
           s.studentID, s.name, s.birth.day, s.birth.month, s.birth.year, s.GPA);
}

static void InitList(LIST *l) {
    l->first = NULL;
    l->last = NULL;
}

static NODE *GetNode(Student x) {
    NODE *p = (NODE *)malloc(sizeof(NODE));
    if (!p) {
        return NULL;
    }
    p->data = x;
    p->link = NULL;
    return p;
}

static void AddFirst(LIST *l, NODE *new_ele) {
    if (!new_ele) {
        return;
    }
    if (l->first == NULL) {
        l->first = new_ele;
        l->last = new_ele;
    } else {
        new_ele->link = l->first;
        l->first = new_ele;
    }
}

static void AddLast(LIST *l, NODE *new_ele) {
    if (!new_ele) {
        return;
    }
    if (l->first == NULL) {
        l->first = new_ele;
        l->last = new_ele;
    } else {
        l->last->link = new_ele;
        l->last = new_ele;
    }
}

static NODE *SearchNode(LIST l, Student x) {
    for (NODE *p = l.first; p != NULL; p = p->link) {
        if (strcmp(p->data.studentID, x.studentID) == 0) {
            return p;
        }
    }
    return NULL;
}

static void AddAfter(LIST *l, NODE *new_ele, NODE *q) {
    if (!new_ele) {
        return;
    }
    if (q == NULL) {
        AddFirst(l, new_ele);
        return;
    }
    new_ele->link = q->link;
    q->link = new_ele;
    if (q == l->last) {
        l->last = new_ele;
    }
}

static void PrintList(LIST l) {
    for (NODE *p = l.first; p != NULL; p = p->link) {
        print_student(p->data);
    }
}

static void RemoveFirst(LIST *l) {
    if (l->first == NULL) {
        return;
    }
    NODE *p = l->first;
    l->first = l->first->link;
    if (l->first == NULL) {
        l->last = NULL;
    }
    free(p);
}

static void RemoveLast(LIST *l) {
    if (l->first == NULL) {
        return;
    }
    if (l->first == l->last) {
        free(l->first);
        l->first = NULL;
        l->last = NULL;
        return;
    }
    NODE *p = l->first;
    while (p->link != l->last) {
        p = p->link;
    }
    free(l->last);
    l->last = p;
    l->last->link = NULL;
}

static void ClearList(LIST *l) {
    while (l->first != NULL) {
        RemoveFirst(l);
    }
}

static void InitDList(DLIST *l) {
    l->first = NULL;
    l->last = NULL;
}

static DNODE *CreateDNode(Student x) {
    DNODE *p = (DNODE *)malloc(sizeof(DNODE));
    if (!p) {
        return NULL;
    }
    p->data = x;
    p->prev = NULL;
    p->next = NULL;
    return p;
}

static void DAddLast(DLIST *l, DNODE *p) {
    if (!p) {
        return;
    }
    if (l->first == NULL) {
        l->first = p;
        l->last = p;
    } else {
        p->prev = l->last;
        l->last->next = p;
        l->last = p;
    }
}

static void DRemoveNode(DLIST *l, DNODE *p) {
    if (!p) {
        return;
    }
    if (p->prev) {
        p->prev->next = p->next;
    } else {
        l->first = p->next;
    }
    if (p->next) {
        p->next->prev = p->prev;
    } else {
        l->last = p->prev;
    }
    p->prev = NULL;
    p->next = NULL;
}

static void DPrintList(DLIST l) {
    for (DNODE *p = l.first; p != NULL; p = p->next) {
        print_student(p->data);
    }
}

static void DClear(DLIST *l) {
    DNODE *p = l->first;
    while (p) {
        DNODE *next = p->next;
        free(p);
        p = next;
    }
    l->first = NULL;
    l->last = NULL;
}

static int DReadFile(const char *filename, DLIST *l) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        return 0;
    }

    int n = 0;
    if (fscanf(f, "%d\n", &n) != 1 || n < 0) {
        fclose(f);
        return 0;
    }

    for (int i = 0; i < n; ++i) {
        Student s;
        unsigned d, m, y;
        int ok = fscanf(f, " %10[^;];%49[^;];%u/%u/%u;%f",
                        s.studentID, s.name, &d, &m, &y, &s.GPA);
        if (ok != 6) {
            fclose(f);
            return 0;
        }
        s.birth.day = (unsigned char)d;
        s.birth.month = (unsigned char)m;
        s.birth.year = y;
        DAddLast(l, CreateDNode(s));
    }
    fclose(f);
    return 1;
}

static int DWriteFile(const char *filename, DLIST l) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        return 0;
    }

    int count = 0;
    for (DNODE *p = l.first; p != NULL; p = p->next) {
        ++count;
    }
    fprintf(f, "%d\n", count);
    for (DNODE *p = l.first; p != NULL; p = p->next) {
        fprintf(f, "%s;%s;%02u/%02u/%04u;%.2f\n",
                p->data.studentID, p->data.name,
                p->data.birth.day, p->data.birth.month, p->data.birth.year,
                p->data.GPA);
    }
    fclose(f);
    return 1;
}

static void MoveStudentsUnderFive(DLIST *source, DLIST *below_five) {
    DNODE *p = source->first;
    while (p) {
        DNODE *next = p->next;
        if (p->data.GPA < 5.0f) {
            DRemoveNode(source, p);
            DAddLast(below_five, p);
        }
        p = next;
    }
}

static void demo_singly_list(void) {
    LIST l;
    InitList(&l);

    Student a = make_student("22207056", "Luong Hai Long", 20, 7, 2004, 8.2f);
    Student b = make_student("22207011", "Nguyen An", 2, 1, 2003, 7.4f);
    Student c = make_student("22207099", "Tran Binh", 15, 9, 2004, 8.9f);
    Student d = make_student("22207022", "Pham Chi", 30, 12, 2002, 6.9f);

    AddFirst(&l, GetNode(b));
    AddLast(&l, GetNode(c));
    AddFirst(&l, GetNode(a));

    NODE *q = SearchNode(l, b);
    AddAfter(&l, GetNode(d), q);

    printf("Singly linked list after insertion:\n");
    PrintList(l);

    printf("\nSearch for student ID 22207011:\n");
    NODE *found = SearchNode(l, b);
    if (found) {
        print_student(found->data);
    }

    RemoveFirst(&l);
    RemoveLast(&l);
    printf("\nAfter RemoveFirst and RemoveLast:\n");
    PrintList(l);

    ClearList(&l);
}

static void demo_doubly_list(void) {
    DLIST all;
    DLIST weak;
    InitDList(&all);
    InitDList(&weak);

    if (!DReadFile("data/data.txt", &all)) {
        printf("Could not read data/data.txt\n");
        return;
    }

    MoveStudentsUnderFive(&all, &weak);
    DWriteFile("outputs/gpa_ge_5.txt", all);
    DWriteFile("outputs/gpa_lt_5.txt", weak);

    printf("\nRecords with GPA >= 5:\n");
    DPrintList(all);
    printf("\nRecords with GPA < 5 moved to the second list:\n");
    DPrintList(weak);

    DClear(&all);
    DClear(&weak);
}

int main(void) {
    ensure_dir("outputs");
    printf("LAB 05 - LINKED LISTS\n\n");
    demo_singly_list();
    demo_doubly_list();
    return 0;
}
