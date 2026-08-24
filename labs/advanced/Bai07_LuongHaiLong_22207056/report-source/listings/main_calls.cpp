int main() {
    TestSummary summary;
    int stackValue = 0;
    int queueValue = 0;

    Stack stack;
    Init(stack);
    summary.Check(Empty(stack), "Empty(stack) = true sau Init");
    summary.Check(Push(stack, 10), "Push(10)");
    summary.Check(Push(stack, 20), "Push(20)");
    summary.Check(Push(stack, 30), "Push(30)");
    summary.Check(Top(stack, stackValue) && stackValue == 30, "Top() = 30");
    summary.Check(Pop(stack, stackValue) && stackValue == 30, "Pop() = 30");

    Queue queue;
    Init(queue);
    summary.Check(Empty(queue), "Empty(queue) = true sau Init");
    summary.Check(EnQueue(queue, 10), "EnQueue(10)");
    summary.Check(EnQueue(queue, 20), "EnQueue(20)");
    summary.Check(EnQueue(queue, 30), "EnQueue(30)");
    summary.Check(Front(queue, queueValue) && queueValue == 10, "Front() = 10");
    summary.Check(DeQueue(queue, queueValue) && queueValue == 10,
                  "DeQueue() = 10");

    bool executionOk = false;
    bool result = IsPalindromeByQueue("radar", true, executionOk);
    summary.Check(executionOk && result, "\"radar\" đối xứng");
    result = IsPalindromeByQueue("data", true, executionOk);
    summary.Check(executionOk && !result, "\"data\" không đối xứng");
    // Bản đầy đủ in trạng thái sau từng lời gọi và giải phóng mọi node.
    return summary.passed == summary.total ? EXIT_SUCCESS : EXIT_FAILURE;
}
