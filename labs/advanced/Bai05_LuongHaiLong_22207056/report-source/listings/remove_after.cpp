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
