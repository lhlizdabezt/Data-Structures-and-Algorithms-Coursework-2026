NODE *SearchNode(LIST l, Student x) {
    for (NODE *p = l.first; p != nullptr; p = p->link) {
        if (strcmp(p->data.studentID, x.studentID) == 0) {
            return p;
        }
    }
    return nullptr;
}
