/* Structure of a Linked List node
class Node {
  public:
    int data;
    Node* next;

    Node(int x) {
        data = x;
        next = nullptr;
    }
};
*/
class Solution {
    Node* reverse(Node* head) {
        Node* prev = nullptr;
        
        while (head) {
            Node* nextNode = head->next;
            head->next = prev;
            prev = head;
            head = nextNode;
        }
        
        return prev;
    }
    
  public:
    Node *compute(Node *head) {
        head = reverse(head);
        
        int maxVal = head->data;
        Node* curr = head;
        
        while (curr && curr->next) {
            if (curr->next->data < maxVal) {
                Node* del = curr->next;
                curr->next = del->next;
                delete del;
            } else {
                curr = curr->next;
                maxVal = curr->data;
            }
        }
        
        return reverse(head);
        
    }
};