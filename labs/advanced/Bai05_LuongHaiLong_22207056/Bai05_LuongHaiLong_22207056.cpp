/*
 * LAB 05 - LINKED LISTS
 * Student   : Luong Hai Long
 * Student ID: 22207056
 *
 * Required work: a singly linked list with the assigned operations.
 * Advanced 3  : move students with GPA < 5 from the source list to a
 *               second list. Test records are created directly in main.
 *
 * Build from this directory:
 *   g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 \
 *       Bai05_LuongHaiLong_22207056.cpp -o Bai05_LuongHaiLong_22207056.exe
 */

#include <cstdio>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <new>

using namespace std;

struct Birth {
    unsigned char day;
    unsigned char month;
    unsigned int year;
};

struct Student {
    char name[50];
    Birth birth;
    // Student IDs contain eight digits plus one null terminator.
    char studentID[9];
    float GPA;
};

struct NODE {
    Student data;
    NODE *link;
};

struct LIST {
    NODE *first;
    NODE *last;
};

Student CreateStudent(const char *id, const char *name, unsigned day,
                      unsigned month, unsigned year, float gpa) {
    Student student{};
    snprintf(student.studentID, sizeof(student.studentID), "%s", id);
    snprintf(student.name, sizeof(student.name), "%s", name);
    student.birth.day = static_cast<unsigned char>(day);
    student.birth.month = static_cast<unsigned char>(month);
    student.birth.year = year;
    student.GPA = gpa;
    return student;
}

void PrintStudent(const Student &student) {
    cout << left << setw(8) << student.studentID << " | " << setw(16)
         << student.name << " | " << setfill('0') << right << setw(2)
         << static_cast<unsigned>(student.birth.day) << '/' << setw(2)
         << static_cast<unsigned>(student.birth.month) << '/' << setw(4)
         << student.birth.year << setfill(' ') << " | GPA " << fixed
         << setprecision(2) << student.GPA << '\n';
}

void InitList(LIST &l) {
    l.first = nullptr;
    l.last = nullptr;
}

NODE *GetNode(Student x) {
    NODE *newNode = new (nothrow) NODE;
    if (newNode == nullptr) {
        return nullptr;
    }
    newNode->data = x;
    newNode->link = nullptr;
    return newNode;
}

void AddFirst(LIST &l, NODE *new_ele) {
    if (new_ele == nullptr) {
        return;
    }
    if (l.first == nullptr) {
        l.first = new_ele;
        l.last = new_ele;
        return;
    }
    new_ele->link = l.first;
    l.first = new_ele;
}

void AddLast(LIST &l, NODE *new_ele) {
    if (new_ele == nullptr) {
        return;
    }
    if (l.first == nullptr) {
        l.first = new_ele;
        l.last = new_ele;
        return;
    }
    l.last->link = new_ele;
    l.last = new_ele;
}

NODE *SearchNode(LIST l, Student x) {
    for (NODE *p = l.first; p != nullptr; p = p->link) {
        if (strcmp(p->data.studentID, x.studentID) == 0) {
            return p;
        }
    }
    return nullptr;
}

void AddAfter(LIST &l, NODE *new_ele, NODE *q) {
    if (new_ele == nullptr) {
        return;
    }
    if (q == nullptr) {
        AddFirst(l, new_ele);
        return;
    }
    new_ele->link = q->link;
    q->link = new_ele;
    if (q == l.last) {
        l.last = new_ele;
    }
}

void PrintList(LIST l) {
    if (l.first == nullptr) {
        cout << "(empty)\nfirst = NULL, last = NULL\n";
        return;
    }

    int index = 1;
    for (NODE *p = l.first; p != nullptr; p = p->link) {
        cout << '[' << index++ << "] ";
        PrintStudent(p->data);
    }

    cout << "Links: ";
    for (NODE *p = l.first; p != nullptr; p = p->link) {
        cout << p->data.studentID << " -> ";
    }
    cout << "NULL\nfirst = " << l.first->data.studentID
         << ", last = " << l.last->data.studentID << '\n';
}

void RemoveFirst(LIST &l) {
    if (l.first == nullptr) {
        return;
    }
    NODE *deletedNode = l.first;
    l.first = l.first->link;
    if (l.first == nullptr) {
        l.last = nullptr;
    }
    delete deletedNode;
}

void RemoveLast(LIST &l) {
    if (l.first == nullptr) {
        return;
    }
    if (l.first == l.last) {
        delete l.first;
        l.first = nullptr;
        l.last = nullptr;
        return;
    }

    NODE *previous = l.first;
    while (previous->link != l.last) {
        previous = previous->link;
    }
    delete l.last;
    l.last = previous;
    l.last->link = nullptr;
}

// RemoveAfter demonstrates the node-removal operation discussed in Lab 05.
void RemoveAfter(LIST &l, NODE *q) {
    if (q == nullptr || q->link == nullptr) {
        return;
    }
    NODE *deletedNode = q->link;
    q->link = deletedNode->link;
    if (deletedNode == l.last) {
        l.last = q;
    }
    delete deletedNode;
}

void ClearList(LIST &l) {
    while (l.first != nullptr) {
        RemoveFirst(l);
    }
}

// Advanced 3: detach each GPA < 5 node from source and append that node to belowFive.
void MoveStudentsBelowFive(LIST &source, LIST &belowFive) {
    NODE *previous = nullptr;
    NODE *current = source.first;

    while (current != nullptr) {
        NODE *nextNode = current->link;
        if (current->data.GPA < 5.0f) {
            if (previous == nullptr) {
                source.first = nextNode;
            } else {
                previous->link = nextNode;
            }

            if (current == source.last) {
                source.last = previous;
            }

            current->link = nullptr;
            AddLast(belowFive, current);
        } else {
            previous = current;
        }
        current = nextNode;
    }

    if (source.first == nullptr) {
        source.last = nullptr;
    }
}

int main() {
    cout << "LAB 05 - LINKED LISTS\n";
    cout << "Student: Luong Hai Long - Student ID: 22207056\n\n";

    // Required work: call every assigned operation directly from main.
    Student longStudent = CreateStudent("22207056", "Luong Hai Long", 20, 7, 2004, 8.20f);
    Student anStudent = CreateStudent("22207011", "Nguyen An", 2, 1, 2003, 7.40f);
    Student binhStudent = CreateStudent("22207099", "Tran Binh", 15, 9, 2004, 8.90f);
    Student chiStudent = CreateStudent("22207022", "Pham Chi", 30, 12, 2002, 6.90f);
    Student dungStudent = CreateStudent("22207077", "Le Dung", 5, 5, 2005, 9.10f);

    LIST singlyList;
    InitList(singlyList);
    cout << "[1] InitList:\n";
    PrintList(singlyList);

    AddFirst(singlyList, GetNode(anStudent));
    cout << "\n[2] AddFirst(22207011):\n";
    PrintList(singlyList);

    AddLast(singlyList, GetNode(binhStudent));
    cout << "\n[3] AddLast(22207099):\n";
    PrintList(singlyList);

    AddFirst(singlyList, GetNode(longStudent));
    cout << "\n[4] AddFirst(22207056):\n";
    PrintList(singlyList);

    NODE *q = SearchNode(singlyList, anStudent);
    cout << "\n[5] SearchNode(22207011): " << (q == nullptr ? "NOT FOUND" : "FOUND")
         << '\n';
    AddAfter(singlyList, GetNode(chiStudent), q);
    cout << "[6] AddAfter(22207022, q = 22207011):\n";
    PrintList(singlyList);

    q = SearchNode(singlyList, binhStudent);
    cout << "\n[7] SearchNode(22207099): " << (q == nullptr ? "NOT FOUND" : "FOUND")
         << '\n';
    AddAfter(singlyList, GetNode(dungStudent), q);
    cout << "[8] AddAfter(22207077, q = 22207099 is last):\n";
    PrintList(singlyList);

    q = SearchNode(singlyList, chiStudent);
    cout << "\n[9] SearchNode(22207022): " << (q == nullptr ? "NOT FOUND" : "FOUND")
         << '\n';
    RemoveAfter(singlyList, q);
    cout << "[10] RemoveAfter(q = 22207022), removing node 22207099:\n";
    PrintList(singlyList);

    NODE *found = SearchNode(singlyList, anStudent);
    cout << "\n[11] SearchNode(22207011) - record in the matching node:\n";
    if (found != nullptr) {
        PrintStudent(found->data);
    }

    RemoveFirst(singlyList);
    cout << "\n[12] RemoveFirst:\n";
    PrintList(singlyList);

    RemoveLast(singlyList);
    cout << "\n[13] RemoveLast:\n";
    PrintList(singlyList);

    ClearList(singlyList);
    cout << "\n[14] ClearList:\n";
    PrintList(singlyList);

    // Advanced 3: two singly linked lists with records created directly in main.
    Student advancedLong = CreateStudent("22207056", "Luong Hai Long", 20, 7, 2004, 8.20f);
    Student advancedAn = CreateStudent("22207011", "Nguyen An", 2, 1, 2003, 4.40f);
    Student advancedBinh = CreateStudent("22207099", "Tran Binh", 15, 9, 2004, 8.90f);
    Student advancedChi = CreateStudent("22207022", "Pham Chi", 30, 12, 2002, 3.90f);
    Student advancedDung = CreateStudent("22207077", "Le Dung", 5, 5, 2005, 9.10f);
    Student advancedEm = CreateStudent("22207033", "Hoang Em", 12, 3, 2004, 7.80f);
    Student advancedGiang = CreateStudent("22207044", "Do Giang", 1, 1, 2004, 4.95f);

    LIST allStudents;
    LIST belowFive;
    InitList(allStudents);
    InitList(belowFive);
    cout << "\nADVANCED EXERCISE 3 - FILTERING WITH TWO SINGLY LINKED LISTS\n";
    cout << "[15] InitList(allStudents), InitList(belowFive):\n";
    cout << "Source list:\n";
    PrintList(allStudents);
    cout << "GPA < 5 list:\n";
    PrintList(belowFive);

    AddLast(allStudents, GetNode(advancedLong));
    cout << "\n[16] AddLast(22207056, GPA 8.20) to the source list:\n";
    PrintList(allStudents);

    AddLast(allStudents, GetNode(advancedAn));
    cout << "\n[17] AddLast(22207011, GPA 4.40) to the source list:\n";
    PrintList(allStudents);

    AddLast(allStudents, GetNode(advancedBinh));
    cout << "\n[18] AddLast(22207099, GPA 8.90) to the source list:\n";
    PrintList(allStudents);

    AddLast(allStudents, GetNode(advancedChi));
    cout << "\n[19] AddLast(22207022, GPA 3.90) to the source list:\n";
    PrintList(allStudents);

    AddLast(allStudents, GetNode(advancedDung));
    cout << "\n[20] AddLast(22207077, GPA 9.10) to the source list:\n";
    PrintList(allStudents);

    AddLast(allStudents, GetNode(advancedEm));
    cout << "\n[21] AddLast(22207033, GPA 7.80) to the source list:\n";
    PrintList(allStudents);

    AddLast(allStudents, GetNode(advancedGiang));
    cout << "\n[22] AddLast(22207044, GPA 4.95) to the source list:\n";
    PrintList(allStudents);

    MoveStudentsBelowFive(allStudents, belowFive);
    cout << "\n[23] MoveStudentsBelowFive:\n";
    cout << "Source list (GPA >= 5):\n";
    PrintList(allStudents);
    cout << "Second list (GPA < 5):\n";
    PrintList(belowFive);

    ClearList(allStudents);
    ClearList(belowFive);
    cout << "\n[24] ClearList on both advanced-exercise lists:\n";
    cout << "Source list:\n";
    PrintList(allStudents);
    cout << "Second list:\n";
    PrintList(belowFive);
    return 0;
}
