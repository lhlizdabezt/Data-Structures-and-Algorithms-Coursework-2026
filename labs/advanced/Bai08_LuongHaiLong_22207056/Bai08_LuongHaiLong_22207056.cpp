#include <array>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <new>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

constexpr std::size_t kFullNameCapacity = 21;
constexpr std::size_t kStudentIdCapacity = 11;
constexpr std::size_t kBirthDateCapacity = 11;
constexpr std::size_t kSubjectCount = 5;

struct Student {
    char fullName[kFullNameCapacity];
    char studentId[kStudentIdCapacity];
    char birthDate[kBirthDateCapacity];
    float finalScores[kSubjectCount];
};

struct Node {
    Student data;
    Node* left;
    Node* right;
};

struct BinarySearchTree {
    Node* root;
};

struct Date {
    int day;
    int month;
    int year;
};

// A zero value means that the corresponding field is not part of the filter.
struct BirthQuery {
    int day;
    int month;
    int year;
};

struct TestSummary {
    int passed = 0;
    int total = 0;

    void Check(bool condition, const std::string& description) {
        ++total;
        if (condition) {
            ++passed;
        }
        std::cout << (condition ? "[PASS] " : "[FAIL] ") << description
                  << '\n';
    }
};

void ConfigureUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

std::string Trim(const std::string& text) {
    std::size_t first = 0;
    while (first < text.size() &&
           std::isspace(static_cast<unsigned char>(text[first])) != 0) {
        ++first;
    }

    std::size_t last = text.size();
    while (last > first &&
           std::isspace(static_cast<unsigned char>(text[last - 1])) != 0) {
        --last;
    }
    return text.substr(first, last - first);
}

std::vector<std::string> Split(const std::string& line, char delimiter) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, delimiter)) {
        fields.push_back(Trim(field));
    }
    return fields;
}

bool CopyText(char destination[], std::size_t capacity,
              const std::string& source) {
    if (source.empty() || source.size() >= capacity) {
        return false;
    }
    std::memcpy(destination, source.c_str(), source.size() + 1);
    return true;
}

bool IsLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

int DaysInMonth(int month, int year) {
    static constexpr int days[] = {0, 31, 28, 31, 30, 31, 30,
                                   31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 && IsLeapYear(year)) {
        return 29;
    }
    return days[month];
}

bool ParseDate(const char text[], Date& date) {
    const std::string value(text);
    if (value.size() != 10 || value[2] != '/' || value[5] != '/') {
        return false;
    }

    for (std::size_t i = 0; i < value.size(); ++i) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (std::isdigit(static_cast<unsigned char>(value[i])) == 0) {
            return false;
        }
    }

    date.day = std::stoi(value.substr(0, 2));
    date.month = std::stoi(value.substr(3, 2));
    date.year = std::stoi(value.substr(6, 4));
    return date.year >= 1900 && date.year <= 2100 && date.day >= 1 &&
           date.day <= DaysInMonth(date.month, date.year);
}

bool IsValidStudentId(const char studentId[]) {
    if (std::strlen(studentId) != 10) {
        return false;
    }
    for (const char* character = studentId; *character != '\0'; ++character) {
        if (std::isdigit(static_cast<unsigned char>(*character)) == 0) {
            return false;
        }
    }
    return true;
}

bool IsValidStudent(const Student& student) {
    const std::size_t nameLength = std::strlen(student.fullName);
    if (nameLength == 0 || nameLength > 20 ||
        !IsValidStudentId(student.studentId)) {
        return false;
    }

    Date date{};
    if (!ParseDate(student.birthDate, date)) {
        return false;
    }

    for (float score : student.finalScores) {
        if (!std::isfinite(score) || score < 0.0F || score > 10.0F) {
            return false;
        }
    }
    return true;
}

float AverageScore(const Student& student) {
    float sum = 0.0F;
    for (float score : student.finalScores) {
        sum += score;
    }
    return sum / static_cast<float>(kSubjectCount);
}

bool ParseStudentLine(const std::string& line, Student& student,
                      std::string& error) {
    const std::vector<std::string> fields = Split(line, ';');
    if (fields.size() != 8) {
        error = "each line must contain eight semicolon-separated fields";
        return false;
    }

    if (!CopyText(student.studentId, kStudentIdCapacity, fields[0])) {
        error = "the student ID is empty or exceeds 10 characters";
        return false;
    }
    if (!CopyText(student.fullName, kFullNameCapacity, fields[1])) {
        error = "the full name is empty or exceeds 20 characters";
        return false;
    }
    if (!CopyText(student.birthDate, kBirthDateCapacity, fields[2])) {
        error = "the birth date exceeds the dd/mm/yyyy buffer";
        return false;
    }

    try {
        for (std::size_t i = 0; i < kSubjectCount; ++i) {
            std::size_t parsed = 0;
            student.finalScores[i] = std::stof(fields[i + 3], &parsed);
            if (parsed != fields[i + 3].size()) {
                error = "a course grade contains a nonnumeric character";
                return false;
            }
        }
    } catch (const std::exception&) {
        error = "a course grade cannot be converted to a floating-point value";
        return false;
    }

    if (!IsValidStudent(student)) {
        error = "the record violates a name, student ID, birth-date, or grade constraint";
        return false;
    }
    return true;
}

void InitTree(BinarySearchTree& tree) {
    tree.root = nullptr;
}

Node* CreateNode(const Student& student) {
    return new (std::nothrow) Node{student, nullptr, nullptr};
}

// All student IDs contain exactly 10 digits. strcmp therefore preserves leading
// zeros and produces the same order as a decimal comparison.
int CompareStudentId(const char left[], const char right[]) {
    return std::strcmp(left, right);
}

bool InsertNode(BinarySearchTree& tree, const Student& student) {
    if (!IsValidStudent(student)) {
        return false;
    }

    Node** position = &tree.root;
    while (*position != nullptr) {
        const int order =
            CompareStudentId(student.studentId, (*position)->data.studentId);
        if (order == 0) {
            return false;
        }
        position = order < 0 ? &(*position)->left : &(*position)->right;
    }

    *position = CreateNode(student);
    return *position != nullptr;
}

void ClearTree(Node*& root) {
    if (root == nullptr) {
        return;
    }
    ClearTree(root->left);
    ClearTree(root->right);
    delete root;
    root = nullptr;
}

bool LoadTreeFromFile(const std::string& filename, BinarySearchTree& tree,
                      std::vector<Student>& insertionOrder,
                      std::string& error) {
    std::ifstream input(filename);
    if (!input) {
        error = "unable to open file " + filename;
        return false;
    }

    InitTree(tree);
    insertionOrder.clear();
    std::string line;
    int lineNumber = 0;
    while (std::getline(input, line)) {
        ++lineNumber;
        if (Trim(line).empty()) {
            continue;
        }

        Student student{};
        std::string parseError;
        if (!ParseStudentLine(line, student, parseError)) {
            error = "line " + std::to_string(lineNumber) + ": " + parseError;
            ClearTree(tree.root);
            insertionOrder.clear();
            return false;
        }
        if (!InsertNode(tree, student)) {
            error = "line " + std::to_string(lineNumber) +
                    ": duplicate student ID or node allocation failure";
            ClearTree(tree.root);
            insertionOrder.clear();
            return false;
        }
        insertionOrder.push_back(student);
    }

    if (insertionOrder.empty()) {
        error = "the file contains no valid student records";
        return false;
    }
    return true;
}

void CollectPreorder(const Node* root, std::vector<const Node*>& nodes) {
    if (root == nullptr) {
        return;
    }
    nodes.push_back(root);
    CollectPreorder(root->left, nodes);
    CollectPreorder(root->right, nodes);
}

void CollectInorder(const Node* root, std::vector<const Node*>& nodes) {
    if (root == nullptr) {
        return;
    }
    CollectInorder(root->left, nodes);
    nodes.push_back(root);
    CollectInorder(root->right, nodes);
}

void CollectPostorder(const Node* root, std::vector<const Node*>& nodes) {
    if (root == nullptr) {
        return;
    }
    CollectPostorder(root->left, nodes);
    CollectPostorder(root->right, nodes);
    nodes.push_back(root);
}

std::size_t CountNodes(const Node* root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + CountNodes(root->left) + CountNodes(root->right);
}

bool IsValidBinarySearchTree(const Node* root) {
    std::vector<const Node*> inorder;
    CollectInorder(root, inorder);
    for (std::size_t i = 1; i < inorder.size(); ++i) {
        if (CompareStudentId(inorder[i - 1]->data.studentId,
                             inorder[i]->data.studentId) >= 0) {
            return false;
        }
    }
    return true;
}

const Node* FindByStudentId(const BinarySearchTree& tree,
                            const char targetId[],
                            std::vector<std::string>* trace = nullptr) {
    const Node* current = tree.root;
    int step = 1;
    while (current != nullptr) {
        const int order = CompareStudentId(targetId, current->data.studentId);
        if (trace != nullptr) {
            std::ostringstream message;
            message << "Step " << step << ": strcmp(\"" << targetId
                    << "\", \"" << current->data.studentId << "\") ";
            if (order == 0) {
                message << "= 0 -> found";
            } else if (order < 0) {
                message << "< 0 -> visit the left subtree";
            } else {
                message << "> 0 -> visit the right subtree";
            }
            trace->push_back(message.str());
        }

        if (order == 0) {
            return current;
        }
        current = order < 0 ? current->left : current->right;
        ++step;
    }
    if (trace != nullptr) {
        trace->push_back("Reached nullptr -> the target student ID does not exist");
    }
    return nullptr;
}

void FindByNameNlr(const Node* root, const char targetName[],
                   std::vector<const Node*>& matches,
                   std::vector<std::string>* trace = nullptr) {
    if (root == nullptr) {
        return;
    }

    const bool equal = std::strcmp(root->data.fullName, targetName) == 0;
    if (trace != nullptr) {
        std::ostringstream message;
        message << root->data.studentId << " | \"" << root->data.fullName
                << "\" " << (equal ? "= " : "!= ") << "\"" << targetName
                << "\"";
        trace->push_back(message.str());
    }
    if (equal) {
        matches.push_back(root);
    }

    FindByNameNlr(root->left, targetName, matches, trace);
    FindByNameNlr(root->right, targetName, matches, trace);
}

void FilterByAverage(const Node* root, float minimum, float maximum,
                     std::vector<const Node*>& matches) {
    if (root == nullptr) {
        return;
    }
    FilterByAverage(root->left, minimum, maximum, matches);
    const float average = AverageScore(root->data);
    if (average >= minimum && average <= maximum) {
        matches.push_back(root);
    }
    FilterByAverage(root->right, minimum, maximum, matches);
}

bool MatchesBirthQuery(const Student& student, const BirthQuery& query) {
    Date date{};
    if (!ParseDate(student.birthDate, date)) {
        return false;
    }
    return (query.day == 0 || date.day == query.day) &&
           (query.month == 0 || date.month == query.month) &&
           (query.year == 0 || date.year == query.year);
}

void FilterByBirth(const Node* root, const BirthQuery& query,
                   std::vector<const Node*>& matches) {
    if (root == nullptr) {
        return;
    }
    FilterByBirth(root->left, query, matches);
    if (MatchesBirthQuery(root->data, query)) {
        matches.push_back(root);
    }
    FilterByBirth(root->right, query, matches);
}

Node* FindMinimum(Node* root) {
    if (root == nullptr) {
        return nullptr;
    }
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

bool DeleteByStudentId(Node*& root, const char targetId[]) {
    if (root == nullptr) {
        return false;
    }

    const int order = CompareStudentId(targetId, root->data.studentId);
    if (order < 0) {
        return DeleteByStudentId(root->left, targetId);
    }
    if (order > 0) {
        return DeleteByStudentId(root->right, targetId);
    }

    if (root->left == nullptr) {
        Node* removed = root;
        root = root->right;
        delete removed;
        return true;
    }
    if (root->right == nullptr) {
        Node* removed = root;
        root = root->left;
        delete removed;
        return true;
    }

    // Two children: copy the inorder successor record, then remove that successor node.
    Node* successor = FindMinimum(root->right);
    const Student replacement = successor->data;
    root->data = replacement;
    return DeleteByStudentId(root->right, replacement.studentId);
}

void CollectStudentIdsByName(const Node* root, const char targetName[],
                             std::vector<std::string>& studentIds) {
    if (root == nullptr) {
        return;
    }
    if (std::strcmp(root->data.fullName, targetName) == 0) {
        studentIds.emplace_back(root->data.studentId);
    }
    CollectStudentIdsByName(root->left, targetName, studentIds);
    CollectStudentIdsByName(root->right, targetName, studentIds);
}

void CollectStudentIdsByBirthDate(const Node* root, const char birthDate[],
                                  std::vector<std::string>& studentIds) {
    if (root == nullptr) {
        return;
    }
    if (std::strcmp(root->data.birthDate, birthDate) == 0) {
        studentIds.emplace_back(root->data.studentId);
    }
    CollectStudentIdsByBirthDate(root->left, birthDate, studentIds);
    CollectStudentIdsByBirthDate(root->right, birthDate, studentIds);
}

std::size_t DeleteByName(BinarySearchTree& tree, const char targetName[]) {
    std::vector<std::string> studentIds;
    CollectStudentIdsByName(tree.root, targetName, studentIds);
    std::size_t removed = 0;
    for (const std::string& studentId : studentIds) {
        if (DeleteByStudentId(tree.root, studentId.c_str())) {
            ++removed;
        }
    }
    return removed;
}

std::size_t DeleteByBirthDate(BinarySearchTree& tree,
                              const char targetDate[]) {
    Date parsed{};
    if (!ParseDate(targetDate, parsed)) {
        return 0;
    }

    std::vector<std::string> studentIds;
    CollectStudentIdsByBirthDate(tree.root, targetDate, studentIds);
    std::size_t removed = 0;
    for (const std::string& studentId : studentIds) {
        if (DeleteByStudentId(tree.root, studentId.c_str())) {
            ++removed;
        }
    }
    return removed;
}

void PrintStudent(const Student& student) {
    std::cout << student.studentId << " | " << std::left << std::setw(16)
              << student.fullName << std::right << " | " << student.birthDate
              << " | GPA = " << std::fixed << std::setprecision(2)
              << AverageScore(student) << '\n';
}

void PrintStudents(const std::vector<const Node*>& nodes,
                   const std::string& emptyMessage = "No results") {
    if (nodes.empty()) {
        std::cout << emptyMessage << '\n';
        return;
    }
    for (const Node* node : nodes) {
        PrintStudent(node->data);
    }
}

void PrintTraversal(const std::string& label,
                    const std::vector<const Node*>& nodes) {
    std::cout << label << ": ";
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        if (i > 0) {
            std::cout << " -> ";
        }
        std::cout << nodes[i]->data.studentId;
    }
    std::cout << '\n';
}

void PrintTreeStructure(const Node* root, const std::string& prefix,
                        const std::string& relation) {
    if (root == nullptr) {
        return;
    }
    std::cout << prefix << relation << root->data.studentId << " | "
              << root->data.fullName << '\n';
    PrintTreeStructure(root->left, prefix + "    ", "L-- ");
    PrintTreeStructure(root->right, prefix + "    ", "R-- ");
}

bool ReloadTree(const std::string& filename, BinarySearchTree& tree) {
    std::vector<Student> ignored;
    std::string error;
    const bool loaded = LoadTreeFromFile(filename, tree, ignored, error);
    if (!loaded) {
        std::cout << "Tree reload error: " << error << '\n';
    }
    return loaded;
}

int main() {
    ConfigureUtf8Console();
    const std::string dataFile = "data/students.txt";
    TestSummary summary;

    std::cout << "LAB 08 - STUDENT RECORDS IN A BINARY SEARCH TREE\n";
    std::cout << "Student: Luong Hai Long - Student ID: 22207056\n\n";

    BinarySearchTree tree{};
    std::vector<Student> insertionOrder;
    std::string loadError;
    const bool loaded =
        LoadTreeFromFile(dataFile, tree, insertionOrder, loadError);
    summary.Check(loaded, "Load the file and insert each student into the BST");
    if (!loaded) {
        std::cout << "Details: " << loadError << '\n';
        return EXIT_FAILURE;
    }

    std::cout << "\nI. INPUT DATA AND NODE INSERTION\n";
    for (std::size_t i = 0; i < insertionOrder.size(); ++i) {
        std::cout << std::setw(2) << (i + 1) << ". ";
        PrintStudent(insertionOrder[i]);
    }
    summary.Check(CountNodes(tree.root) == 10,
                  "The tree contains 10 students, satisfying the minimum of eight");
    summary.Check(IsValidBinarySearchTree(tree.root),
                  "Inorder traversal yields strictly increasing student IDs");
    const std::size_t countBeforeDuplicate = CountNodes(tree.root);
    summary.Check(!InsertNode(tree, insertionOrder.front()) &&
                      CountNodes(tree.root) == countBeforeDuplicate,
                  "InsertNode rejects a duplicate student ID without changing the node count");
    Student invalidStudent = insertionOrder.front();
    std::strcpy(invalidStudent.studentId, "123");
    summary.Check(!InsertNode(tree, invalidStudent) &&
                      CountNodes(tree.root) == countBeforeDuplicate,
                  "InsertNode rejects a student ID that does not contain 10 digits");

    std::cout << "\nII. TREE STRUCTURE AND THREE TRAVERSAL ORDERS\n";
    PrintTreeStructure(tree.root, "", "ROOT ");
    std::vector<const Node*> preorder;
    std::vector<const Node*> inorder;
    std::vector<const Node*> postorder;
    CollectPreorder(tree.root, preorder);
    CollectInorder(tree.root, inorder);
    CollectPostorder(tree.root, postorder);
    PrintTraversal("NLR (preorder)", preorder);
    PrintTraversal("LNR (inorder)", inorder);
    PrintTraversal("LRN (postorder)", postorder);

    std::cout << "\nIII. SEARCH BY STUDENT ID AND FULL NAME\n";
    std::vector<std::string> idTrace;
    const Node* foundById =
        FindByStudentId(tree, "2026000043", &idTrace);
    std::cout << "Input student ID: 2026000043\n";
    for (const std::string& step : idTrace) {
        std::cout << "  " << step << '\n';
    }
    if (foundById != nullptr) {
        std::cout << "Output: ";
        PrintStudent(foundById->data);
    }
    summary.Check(foundById != nullptr &&
                      std::strcmp(foundById->data.fullName, "Le Thu Trang") == 0,
                  "Student ID search follows the correct branch and returns Le Thu Trang");
    summary.Check(FindByStudentId(tree, "2026000070") == nullptr,
                  "A missing student ID returns nullptr");

    std::vector<const Node*> foundByName;
    std::vector<std::string> nameTrace;
    FindByNameNlr(tree.root, "Nguyen Minh Anh", foundByName, &nameTrace);
    std::cout << "\nInput full name: Nguyen Minh Anh\n";
    std::cout << "Rule: exact, case-sensitive strcmp comparison in preorder\n";
    for (const std::string& step : nameTrace) {
        std::cout << "  " << step << '\n';
    }
    std::cout << "Output (" << foundByName.size() << " students):\n";
    PrintStudents(foundByName);
    summary.Check(foundByName.size() == 2,
                  "Name search returns both records with the exact full name");

    std::cout << "\nIV. FILTER BY GPA AND BIRTH DATE\n";
    std::vector<const Node*> averageMatches;
    FilterByAverage(tree.root, 8.0F, 10.0F, averageMatches);
    std::cout << "Input GPA: closed interval [8.00, 10.00]\n";
    std::cout << "Method: GPA = (g1 + g2 + g3 + g4 + g5) / 5; inorder traversal\n";
    std::cout << "Output (" << averageMatches.size() << " students):\n";
    PrintStudents(averageMatches);
    summary.Check(averageMatches.size() == 4,
                  "The GPA filter [8,10] returns exactly four students");

    const BirthQuery bornIn2005{0, 0, 2005};
    std::vector<const Node*> birthMatches;
    FilterByBirth(tree.root, bornIn2005, birthMatches);
    std::cout << "\nInput birth date: day = 0, month = 0, year = 2005\n";
    std::cout << "Method: zero is a wildcard; compare only the year field\n";
    std::cout << "Output (" << birthMatches.size() << " students):\n";
    PrintStudents(birthMatches);
    summary.Check(birthMatches.size() == 4,
                  "The birth-year filter for 2005 returns exactly four students");

    const BirthQuery exactBirthDate{20, 10, 2004};
    std::vector<const Node*> exactBirthMatches;
    FilterByBirth(tree.root, exactBirthDate, exactBirthMatches);
    std::cout << "\nInput birth date: day = 20, month = 10, year = 2004\n";
    std::cout << "Method: compare day, month, and year simultaneously\n";
    std::cout << "Output (" << exactBirthMatches.size() << " students):\n";
    PrintStudents(exactBirthMatches);
    summary.Check(exactBirthMatches.size() == 1 &&
                      std::strcmp(exactBirthMatches.front()->data.studentId,
                                  "2026000056") == 0,
                  "The exact 20/10/2004 filter returns Luong Hai Long");

    std::cout << "\nV. DELETE BY STUDENT ID, FULL NAME, AND BIRTH DATE\n";
    BinarySearchTree deleteByIdTree{};
    if (!ReloadTree(dataFile, deleteByIdTree)) {
        ClearTree(tree.root);
        return EXIT_FAILURE;
    }
    std::cout << "\n[A] Student ID to delete: 2026000056 (root with two children)\n";
    const bool removedById =
        DeleteByStudentId(deleteByIdTree.root, "2026000056");
    std::cout << "Output: removed = " << std::boolalpha << removedById
              << ", remaining nodes = " << CountNodes(deleteByIdTree.root)
              << '\n';
    PrintTreeStructure(deleteByIdTree.root, "", "ROOT ");
    summary.Check(removedById && CountNodes(deleteByIdTree.root) == 9 &&
                      IsValidBinarySearchTree(deleteByIdTree.root),
                  "Deleting a two-child node by student ID preserves the BST invariant");

    BinarySearchTree deleteByNameTree{};
    if (!ReloadTree(dataFile, deleteByNameTree)) {
        ClearTree(tree.root);
        ClearTree(deleteByIdTree.root);
        return EXIT_FAILURE;
    }
    std::cout << "\n[B] Full name to delete: Nguyen Minh Anh\n";
    const std::size_t removedByName =
        DeleteByName(deleteByNameTree, "Nguyen Minh Anh");
    std::cout << "Output: removed = " << removedByName
              << ", remaining nodes = " << CountNodes(deleteByNameTree.root)
              << '\n';
    std::vector<const Node*> remainingByName;
    FindByNameNlr(deleteByNameTree.root, "Nguyen Minh Anh", remainingByName);
    summary.Check(removedByName == 2 && remainingByName.empty() &&
                      CountNodes(deleteByNameTree.root) == 8 &&
                      IsValidBinarySearchTree(deleteByNameTree.root),
                  "Deletion by name removes both exact matches");
    std::vector<const Node*> afterDeleteByName;
    CollectInorder(deleteByNameTree.root, afterDeleteByName);
    PrintTraversal("Inorder after deletion by name", afterDeleteByName);

    BinarySearchTree deleteByDateTree{};
    if (!ReloadTree(dataFile, deleteByDateTree)) {
        ClearTree(tree.root);
        ClearTree(deleteByIdTree.root);
        ClearTree(deleteByNameTree.root);
        return EXIT_FAILURE;
    }
    std::cout << "\n[C] Birth date to delete: 22/11/2004"
              << " (node with one child)\n";
    const std::size_t removedByDate =
        DeleteByBirthDate(deleteByDateTree, "22/11/2004");
    std::cout << "Output: removed = " << removedByDate
              << ", remaining nodes = " << CountNodes(deleteByDateTree.root)
              << '\n';
    summary.Check(removedByDate == 1 &&
                      CountNodes(deleteByDateTree.root) == 9 &&
                      IsValidBinarySearchTree(deleteByDateTree.root),
                  "Deletion by birth date reconnects the remaining child correctly");
    std::vector<const Node*> afterDeleteByDate;
    CollectInorder(deleteByDateTree.root, afterDeleteByDate);
    PrintTraversal("Inorder after deletion by birth date", afterDeleteByDate);
    const std::size_t countBeforeMissingDelete =
        CountNodes(deleteByDateTree.root);
    summary.Check(!DeleteByStudentId(deleteByDateTree.root, "2026999999") &&
                      CountNodes(deleteByDateTree.root) ==
                          countBeforeMissingDelete,
                  "Deleting a missing student ID returns false and leaves the tree unchanged");

    std::cout << "\nVI. TEST SUMMARY\n";
    std::cout << "Checks passed: " << summary.passed << '/'
              << summary.total << '\n';
    std::cout << "FINAL RESULT: "
              << (summary.passed == summary.total ? "PASS\n" : "FAIL\n");

    ClearTree(tree.root);
    ClearTree(deleteByIdTree.root);
    ClearTree(deleteByNameTree.root);
    ClearTree(deleteByDateTree.root);
    return summary.passed == summary.total ? EXIT_SUCCESS : EXIT_FAILURE;
}
