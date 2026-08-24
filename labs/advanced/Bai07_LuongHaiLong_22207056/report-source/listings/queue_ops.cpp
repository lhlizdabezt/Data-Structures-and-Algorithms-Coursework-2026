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
