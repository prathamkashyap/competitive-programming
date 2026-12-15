/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
*/

/*

-------------------------------------------------------
Problem 117. Populating Next Right Pointers in Each Node II

Approach : Level Order Traversal (Using Next Pointers)
Pattern  : Tree, Linked List

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Traverse one level using the existing next pointers
while simultaneously building the next level using a
dummy node. Once a level is processed, move to the
head of the next level and repeat.

-------------------------------------------------------

*/

class Solution {
public:
    Node* connect(Node* root) {
        if (!root)
            return nullptr;

        Node* current = root;

        while (current) {
            Node dummy(0);
            Node* tail = &dummy;

            while (current) {
                if (current->left) {
                    tail->next = current->left;
                    tail = tail->next;
                }

                if (current->right) {
                    tail->next = current->right;
                    tail = tail->next;
                }

                current = current->next;
            }

            current = dummy.next;
        }

        return root;
    }
};