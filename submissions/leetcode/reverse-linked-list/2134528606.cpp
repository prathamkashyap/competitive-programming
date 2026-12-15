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
Problem 206. Reverse Linked List

Approach : Iterative Pointer Reversal
Pattern  : Linked List, Two Pointers

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Maintain two pointers:

prev -> already reversed portion
curr -> remaining portion

Save curr->next before changing the link.
Then reverse the current link and move both pointers
forward.

-------------------------------------------------------
*/
// class Solution {
// public:
//     ListNode* reverseList(ListNode* head) {
//         ListNode* prev = nullptr;
//         ListNode* curr = head;
//         while (curr) {
//             ListNode* nextTemp = curr->next;
//             curr->next = prev;
//             prev = curr;
//             curr = nextTemp;
//         }
//         return prev;
//     }
// };


/*
-------------------------------------------------------
Problem 206. Reverse Linked List

Approach : Recursion
Pattern  : Linked List, Recursion

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
First reverse the list after the current node.

After recursion returns, head->next is the last node
of the reversed portion. Make it point back to head,
then set head->next to nullptr to avoid a cycle.

-------------------------------------------------------
*/
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return head;
        }

        ListNode* newHead = reverseList(head->next);

        head->next->next = head;
        head->next = nullptr;

        return newHead;
    }
};