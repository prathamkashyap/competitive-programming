int getLength(Node* head) {
    // temp points to the first node
    Node* temp = head;

    int count = 0;

    // move through the linked list node by node
    while (temp != nullptr) {
        count++;             // one node visited
        temp = temp->next;   // go to the next node
    }

    return count; // total nodes in the list
}

