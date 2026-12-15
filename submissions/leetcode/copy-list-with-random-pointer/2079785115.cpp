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

// class Solution {
// public:
//     Node* copyRandomList(Node* head) {
//         if (!head) return nullptr;

//         unordered_map<Node*, Node*> mp;
//         Node* curr = head;

//         // Pass 1: Create copies
//         while (curr) {
//             mp[curr] = new Node(curr->val);
//             curr = curr->next;
//         }

//         curr = head;

//         // Pass 2: Connect next and random
//         while (curr) {
//             mp[curr]->next = mp[curr->next];
//             mp[curr]->random = mp[curr->random]; 
//             curr = curr->next;
//         }

//         return mp[head];
//     }
// };


/*

-------------------------------------------------------
Problem 138. Copy List with Random Pointer

Approach : Interleaving Nodes
Pattern  : Linked List

Time      : O(n)
Aux Space : O(1)
Output    : O(n)

Key Insight:
Insert every copied node immediately after its original
node. This allows the copied node's random pointer to be
assigned in O(1) using:

copy->random = original->random->next

Finally, detach the copied list from the original list.

-------------------------------------------------------

*/

class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head)
            return head;
        
        Node* curr = head;

        // Step 1: Insert copied nodes
        while (curr) {
            Node* copy = new Node(curr->val);

            copy->next = curr->next;
            curr->next = copy;

            curr = copy->next;
        }

        // Step 2: Set random pointers
        curr = head;

        while (curr) {
            if (curr->random) {
                curr->next->random = curr->random->next;
            }

            curr = curr->next->next;
        }

        // Step 3: Separate the two lists
        curr = head;

        Node* dummy = new Node(0);
        Node* tail = dummy;

        while (curr) {
            Node* copy = curr->next;
            curr->next = copy->next;

            tail->next = copy;
            tail = copy;

            curr = curr->next;
        }

        return dummy->next;
    }
};