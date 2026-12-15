/*

-------------------------------------------------------
Problem 138. Copy List with Random Pointer

Approach : Hash Map
Pattern  : Linked List, Hashing

Time      : O(n)
Aux Space : O(n)
Output    : O(n)

Key Insight:
Maintain a mapping from each original node to its copied
node. First, create all copied nodes. Then, use the map
to correctly assign both the next and random pointers.

-------------------------------------------------------

*/

/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
*/

class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;

        unordered_map<Node*, Node*> mp;
        Node* curr = head;

        // Pass 1: Create copies
        while (curr) {
            mp[curr] = new Node(curr->val);
            curr = curr->next;
        }

        curr = head;

        // Pass 2: Connect next and random
        while (curr) {
            mp[curr]->next = mp[curr->next];
            mp[curr]->random = mp[curr->random]; 
            curr = curr->next;
        }

        return mp[head];
    }
};