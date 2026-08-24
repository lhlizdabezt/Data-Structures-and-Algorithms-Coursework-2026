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
