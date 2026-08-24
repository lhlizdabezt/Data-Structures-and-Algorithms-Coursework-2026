bool IsPalindromeByQueue(const std::string& input, bool printTrace,
                         bool& executionOk) {
    // Trích đoạn lược phần in vết nhưng giữ nguyên thuật toán Queue.
    (void)printTrace;
    executionOk = true;
    if (input.empty()) {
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
    for (auto position = input.rbegin();
         position != input.rend(); ++position) {
        if (!EnQueue(backward, *position)) {
            Clear(forward);
            Clear(backward);
            executionOk = false;
            return false;
        }
    }

    bool palindrome = true;
    while (!Empty(forward)) {
        char leftCharacter = '\0';
        char rightCharacter = '\0';
        if (!DeQueue(forward, leftCharacter) ||
            !DeQueue(backward, rightCharacter)) {
            executionOk = false;
            palindrome = false;
            break;
        }
        if (leftCharacter != rightCharacter) {
            palindrome = false;
            break;
        }
    }

    Clear(forward);
    Clear(backward);
    return palindrome;
}
