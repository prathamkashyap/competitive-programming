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


 /*

-------------------------------------------------------
Problem 61. Rotate List

Approach : Circular Linked List
Pattern  : Linked List

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
First compute the length of the list and connect the
tail to the head, forming a circular linked list.
Reduce k using modulo since rotating by the list length
results in the original list. Move to the new tail,
break the circle, and return the new head.

-------------------------------------------------------

*/

class Solution {
public:
    ListNode* rotateRight(ListNode* head, int k) {
        if (!head || !head->next || k == 0)
            return head;
        
        int length = 1;
        ListNode* tail = head;

        while (tail -> next) {
            tail = tail -> next;
            length++;
        }

        k %= length;
        if (k == 0)
            return head;

        tail->next = head;

        int steps = length - k - 1;
        ListNode* newTail = head;

        while (steps--) {
            newTail = newTail->next;
        }

        ListNode* newHead = newTail->next;
        newTail->next = nullptr;

        return newHead;
    }
};