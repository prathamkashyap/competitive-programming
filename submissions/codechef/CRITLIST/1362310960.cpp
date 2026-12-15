/*
Node is defined as:
class Node{
  public:
  int data;
  Node* next;
  Node(int data){
      this->data = data;
      this->next = nullptr;
  }
}
*/
int solve(Node* head){
    if (head == nullptr || head->next == nullptr || head->next->next == nullptr) {
        return 0;
    }

    int count = 0;

    Node* prev = head;
    Node* curr = head->next;

    while (curr->next != nullptr) {
        Node* next = curr->next;

        if ((curr->data > prev->data && curr->data > next->data) ||
            (curr->data < prev->data && curr->data < next->data)) {
            count++;
        }

        prev = curr;
        curr = next;
    }

    return count;
}
