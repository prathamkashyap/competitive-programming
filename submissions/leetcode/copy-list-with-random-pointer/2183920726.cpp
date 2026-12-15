/*
-------------------------------------------------------
Problem : 138. Copy List with Random Pointer
Approach: Hash Map + Two Passes
Pattern : Linked List / Deep Copy

Time      : O(n)
Aux Space : O(n)

Key Insight:
Map each original node to its copy. Then connect
the copied nodes using the original next and random
pointers through the hash map.
-------------------------------------------------------
*/

#include <unordered_map>

using namespace std;

class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (head == nullptr) {
            return nullptr;
        }

        unordered_map<Node*, Node*> copied;

        Node* curr = head;

        while (curr != nullptr) {
            copied[curr] = new Node(curr->val);
            curr = curr->next;
        }

        curr = head;

        while (curr != nullptr) {
            copied[curr]->next = curr->next ? copied[curr->next] : nullptr;
            copied[curr]->random = curr->random ? copied[curr->random] : nullptr;
            curr = curr->next;
        }

        return copied[head];
    }
};