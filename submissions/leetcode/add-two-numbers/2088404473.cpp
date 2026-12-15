/*

-------------------------------------------------------
Problem 2. Add Two Numbers

Approach : Simulation
Pattern  : Linked List

Time      : O(max(n, m))
Aux Space : O(1)
Output    : O(max(n, m))

Key Insight:
Traverse both linked lists simultaneously while
maintaining a carry. At each step:
- Add the current digits and carry.
- Create a new node with (sum % 10).
- Update carry = sum / 10.
Continue until both lists and the carry are exhausted.

-------------------------------------------------------

*/

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* node = new ListNode(0);
        ListNode* curr = node;
        int carry = 0;
        
        while( l1 || l2 || carry ){
            int sum = carry;
            if (l1){ 
                sum += l1->val; 
                l1 = l1->next;
            }
            if (l2){ 
                sum += l2->val; 
                l2 = l2->next;
            }

            carry = sum / 10;
            curr -> next = new ListNode(sum % 10);
            curr = curr->next;
        }
        return node->next;
    }
};