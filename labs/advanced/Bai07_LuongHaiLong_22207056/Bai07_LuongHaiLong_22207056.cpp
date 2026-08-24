#include <cstdlib>
#include <iostream>
#include <new>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

struct Node {
    int data;
    Node* next;
};

struct Stack {
    Node* top;
};

struct Queue {
    Node* front;
    Node* rear;
};

struct CharNode {
    char data;
    CharNode* next;
};

struct CharQueue {
    CharNode* front;
    CharNode* rear;
};

struct TestSummary {
    int passed = 0;
    int total = 0;

    void Check(bool condition, const std::string& description) {
        ++total;
        if (condition) {
            ++passed;
        }
        std::cout << (condition ? "[PASS] " : "[FAIL] ") << description << '\n';
    }
};

void ConfigureUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

void Init(Stack& stack) {
    stack.top = nullptr;
}

bool Empty(const Stack& stack) {
    return stack.top == nullptr;
}

bool Push(Stack& stack, int value) {
    Node* node = new (std::nothrow) Node{value, stack.top};
    if (node == nullptr) {
        return false;
    }
    stack.top = node;
    return true;
}

bool Top(const Stack& stack, int& value) {
    if (Empty(stack)) {
        return false;
    }
    value = stack.top->data;
    return true;
}

bool Pop(Stack& stack, int& value) {
    if (Empty(stack)) {
        return false;
    }

    Node* removed = stack.top;
    value = removed->data;
    stack.top = removed->next;
    delete removed;
    return true;
}

void Clear(Stack& stack) {
    int removedValue = 0;
    while (Pop(stack, removedValue)) {
    }
}

void PrintStack(const Stack& stack, const std::string& label) {
    std::cout << label << ": ";
    if (Empty(stack)) {
        std::cout << "top = nullptr\n";
        return;
    }

    std::cout << "top -> ";
    for (Node* node = stack.top; node != nullptr; node = node->next) {
        std::cout << node->data << " -> ";
    }
    std::cout << "nullptr\n";
}

void Init(Queue& queue) {
    queue.front = nullptr;
    queue.rear = nullptr;
}

bool Empty(const Queue& queue) {
    return queue.front == nullptr;
}

bool EnQueue(Queue& queue, int value) {
    Node* node = new (std::nothrow) Node{value, nullptr};
    if (node == nullptr) {
        return false;
    }

    if (Empty(queue)) {
        queue.front = node;
        queue.rear = node;
    } else {
        queue.rear->next = node;
        queue.rear = node;
    }
    return true;
}

bool Front(const Queue& queue, int& value) {
    if (Empty(queue)) {
        return false;
    }
    value = queue.front->data;
    return true;
}

bool DeQueue(Queue& queue, int& value) {
    if (Empty(queue)) {
        return false;
    }

    Node* removed = queue.front;
    value = removed->data;
    queue.front = removed->next;
    if (queue.front == nullptr) {
        queue.rear = nullptr;
    }
    delete removed;
    return true;
}

void Clear(Queue& queue) {
    int removedValue = 0;
    while (DeQueue(queue, removedValue)) {
    }
}

void PrintQueue(const Queue& queue, const std::string& label) {
    std::cout << label << ": ";
    if (Empty(queue)) {
        std::cout << "front = rear = nullptr\n";
        return;
    }

    std::cout << "front -> ";
    for (Node* node = queue.front; node != nullptr; node = node->next) {
        std::cout << node->data;
        if (node->next != nullptr) {
            std::cout << " -> ";
        }
    }
    std::cout << " <- rear\n";
}

void Init(CharQueue& queue) {
    queue.front = nullptr;
    queue.rear = nullptr;
}

bool Empty(const CharQueue& queue) {
    return queue.front == nullptr;
}

bool EnQueue(CharQueue& queue, char value) {
    CharNode* node = new (std::nothrow) CharNode{value, nullptr};
    if (node == nullptr) {
        return false;
    }

    if (Empty(queue)) {
        queue.front = node;
        queue.rear = node;
    } else {
        queue.rear->next = node;
        queue.rear = node;
    }
    return true;
}

bool Front(const CharQueue& queue, char& value) {
    if (Empty(queue)) {
        return false;
    }
    value = queue.front->data;
    return true;
}

bool DeQueue(CharQueue& queue, char& value) {
    if (Empty(queue)) {
        return false;
    }

    CharNode* removed = queue.front;
    value = removed->data;
    queue.front = removed->next;
    if (queue.front == nullptr) {
        queue.rear = nullptr;
    }
    delete removed;
    return true;
}

void Clear(CharQueue& queue) {
    char removedValue = '\0';
    while (DeQueue(queue, removedValue)) {
    }
}

void PrintQueue(const CharQueue& queue, const std::string& label) {
    std::cout << label << ": ";
    if (Empty(queue)) {
        std::cout << "front = rear = nullptr\n";
        return;
    }

    std::cout << "front -> ";
    for (CharNode* node = queue.front; node != nullptr; node = node->next) {
        std::cout << '\'' << node->data << '\'';
        if (node->next != nullptr) {
            std::cout << " -> ";
        }
    }
    std::cout << " <- rear\n";
}

bool IsPalindromeByQueue(const std::string& input, bool printTrace,
                         bool& executionOk) {
    executionOk = true;
    if (printTrace) {
        std::cout << "\nInput string: \"" << input << "\"\n";
        std::cout << "Rule: exact, case-sensitive comparison\n";
    }
    if (input.empty()) {
        if (printTrace) {
            std::cout << "Result: NOT A PALINDROME (empty input)\n";
        }
        return false;
    }

    CharQueue forward;
    CharQueue backward;
    Init(forward);
    Init(backward);

    for (char character : input) {
        if (!EnQueue(forward, character)) {
            Clear(forward);
            Clear(backward);
            executionOk = false;
            return false;
        }
    }
    for (auto position = input.rbegin(); position != input.rend();
         ++position) {
        if (!EnQueue(backward, *position)) {
            Clear(forward);
            Clear(backward);
            executionOk = false;
            return false;
        }
    }

    if (printTrace) {
        PrintQueue(forward, "Q_forward");
        PrintQueue(backward, "Q_reverse");
    }

    bool palindrome = true;
    std::size_t step = 1;
    while (!Empty(forward)) {
        char leftCharacter = '\0';
        char rightCharacter = '\0';
        if (!DeQueue(forward, leftCharacter) ||
            !DeQueue(backward, rightCharacter)) {
            executionOk = false;
            palindrome = false;
            break;
        }

        const bool equal = leftCharacter == rightCharacter;
        if (printTrace) {
            std::cout << "Comparison " << step << ": '" << leftCharacter
                      << "' versus '" << rightCharacter << "' -> "
                      << (equal ? "match\n" : "mismatch; stop\n");
        }
        if (!equal) {
            palindrome = false;
            break;
        }
        ++step;
    }

    Clear(forward);
    Clear(backward);
    if (printTrace) {
        std::cout << "Result: "
                  << (palindrome ? "PALINDROME\n" : "NOT A PALINDROME\n");
    }
    return palindrome;
}

int main() {
    ConfigureUtf8Console();
    TestSummary summary;

    std::cout << "LAB 07 - LINKED STACK AND QUEUE\n";
    std::cout << "Student: Luong Hai Long - Student ID: 22207056\n\n";

    std::cout << "I. REQUIRED EXERCISE 1 - STACK\n";
    Stack stack;
    Init(stack);
    PrintStack(stack, "[S0] After Init");
    summary.Check(Empty(stack), "Empty(stack) is true after Init");

    summary.Check(Push(stack, 10), "Push(10) allocates a node");
    PrintStack(stack, "[S1] After Push(10)");
    summary.Check(Push(stack, 20), "Push(20) allocates a node");
    PrintStack(stack, "[S2] After Push(20)");
    summary.Check(Push(stack, 30), "Push(30) allocates a node");
    PrintStack(stack, "[S3] After Push(30)");
    summary.Check(!Empty(stack), "Empty(stack) is false with three nodes");

    int stackValue = 0;
    summary.Check(Top(stack, stackValue) && stackValue == 30,
                  "Top() returns 30 without removing a node");
    PrintStack(stack, "[S4] After Top()");

    summary.Check(Pop(stack, stackValue) && stackValue == 30,
                  "The first Pop() returns 30");
    PrintStack(stack, "[S5] After the first Pop()");
    summary.Check(Pop(stack, stackValue) && stackValue == 20,
                  "The second Pop() returns 20");
    PrintStack(stack, "[S6] After the second Pop()");

    summary.Check(Pop(stack, stackValue) && stackValue == 10,
                  "The third Pop() returns 10 and empties the stack");
    PrintStack(stack, "[S7] After the third Pop()");
    Clear(stack);
    summary.Check(Empty(stack), "The stack is empty after Clear()");
    summary.Check(!Top(stack, stackValue), "Top() rejects an empty stack");
    summary.Check(!Pop(stack, stackValue), "Pop() rejects an empty stack");

    std::cout << "\nII. REQUIRED EXERCISE 2 - QUEUE\n";
    Queue queue;
    Init(queue);
    PrintQueue(queue, "[Q0] After Init");
    summary.Check(Empty(queue), "Empty(queue) is true after Init");

    summary.Check(EnQueue(queue, 10), "EnQueue(10) allocates a node");
    PrintQueue(queue, "[Q1] After EnQueue(10)");
    summary.Check(EnQueue(queue, 20), "EnQueue(20) allocates a node");
    PrintQueue(queue, "[Q2] After EnQueue(20)");
    summary.Check(EnQueue(queue, 30), "EnQueue(30) allocates a node");
    PrintQueue(queue, "[Q3] After EnQueue(30)");
    summary.Check(!Empty(queue), "Empty(queue) is false with three nodes");

    int queueValue = 0;
    summary.Check(Front(queue, queueValue) && queueValue == 10,
                  "Front() returns 10 without removing a node");
    PrintQueue(queue, "[Q4] After Front()");

    summary.Check(DeQueue(queue, queueValue) && queueValue == 10,
                  "The first DeQueue() returns 10");
    PrintQueue(queue, "[Q5] After the first DeQueue()");
    summary.Check(EnQueue(queue, 40), "EnQueue(40) appends a node at rear");
    PrintQueue(queue, "[Q6] After EnQueue(40)");

    summary.Check(DeQueue(queue, queueValue) && queueValue == 20,
                  "The second DeQueue() returns 20");
    summary.Check(DeQueue(queue, queueValue) && queueValue == 30,
                  "The third DeQueue() returns 30");
    summary.Check(DeQueue(queue, queueValue) && queueValue == 40,
                  "The fourth DeQueue() returns 40");
    PrintQueue(queue, "[Q7] After removing every element");
    summary.Check(Empty(queue) && queue.front == nullptr &&
                      queue.rear == nullptr,
                  "An empty queue has front and rear set to nullptr");
    summary.Check(EnQueue(queue, 50),
                  "An empty queue accepts EnQueue(50)");
    PrintQueue(queue, "[Q8] After EnQueue(50) on an empty queue");
    summary.Check(DeQueue(queue, queueValue) && queueValue == 50,
                  "DeQueue() returns 50 after queue reuse");
    PrintQueue(queue, "[Q9] After DeQueue(50)");
    summary.Check(Empty(queue) && queue.front == nullptr &&
                      queue.rear == nullptr,
                  "The reused queue returns to a valid empty state");
    summary.Check(!Front(queue, queueValue),
                  "Front() rejects an empty queue");
    summary.Check(!DeQueue(queue, queueValue),
                  "DeQueue() rejects an empty queue");
    Clear(queue);

    std::cout << "\nIII. ADVANCED EXERCISE 2 - PALINDROME CHECK\n";
    bool executionOk = false;
    bool palindromeResult =
        IsPalindromeByQueue("radar", true, executionOk);
    summary.Check(executionOk && palindromeResult,
                  "\"radar\" is a palindrome");
    palindromeResult = IsPalindromeByQueue("data", true, executionOk);
    summary.Check(executionOk && !palindromeResult,
                  "\"data\" is not a palindrome");
    palindromeResult = IsPalindromeByQueue("level", false, executionOk);
    summary.Check(executionOk && palindromeResult,
                  "\"level\" is a palindrome");
    palindromeResult = IsPalindromeByQueue("Level", false, executionOk);
    summary.Check(executionOk && !palindromeResult,
                  "\"Level\" is not a palindrome under case-sensitive comparison");
    palindromeResult = IsPalindromeByQueue("madam", false, executionOk);
    summary.Check(executionOk && palindromeResult,
                  "\"madam\" is a palindrome");
    palindromeResult = IsPalindromeByQueue("queue", false, executionOk);
    summary.Check(executionOk && !palindromeResult,
                  "\"queue\" is not a palindrome");
    palindromeResult = IsPalindromeByQueue("aa", false, executionOk);
    summary.Check(executionOk && palindromeResult,
                  "\"aa\" is an even-length palindrome");
    palindromeResult = IsPalindromeByQueue("ab", false, executionOk);
    summary.Check(executionOk && !palindromeResult,
                  "\"ab\" is not a palindrome");
    palindromeResult = IsPalindromeByQueue("a", false, executionOk);
    summary.Check(executionOk && palindromeResult,
                  "\"a\" is a one-character palindrome");
    palindromeResult = IsPalindromeByQueue("", false, executionOk);
    summary.Check(executionOk && !palindromeResult,
                  "An empty string is rejected by the input contract");

    std::cout << "\nIV. TEST SUMMARY\n";
    std::cout << "Checks passed: " << summary.passed << '/'
              << summary.total << '\n';
    std::cout << "FINAL RESULT: "
              << (summary.passed == summary.total ? "PASS\n" : "FAIL\n");

    return summary.passed == summary.total ? EXIT_SUCCESS : EXIT_FAILURE;
}
