// struct Node {
//     int data;
//     Node* next;
//     Node(int val) {
//         data = val;
//         next = NULL;
//     }
// };

Node* removeKey(Node* head, int key) {
    // Remove nodes from the beginning
    while (head != NULL && head->data == key) {
        head = head->next;
    }

    if (head == NULL) return NULL;

    Node* curr = head;

    // Remove nodes equal to key
    while (curr->next != NULL) {
        if (curr->next->data == key) {
            curr->next = curr->next->next;
        } else {
            curr = curr->next;
        }
    }

    return head;
}

