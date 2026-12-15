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
Problem 82. Remove Duplicates from Sorted List II

Approach : Two Pointers + Dummy Node
Pattern  : Linked List

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Since the list is sorted, duplicate values appear
consecutively. Use a dummy node and maintain a pointer
to the last confirmed unique node. When duplicates are
detected, skip every node with that value and reconnect
the list, removing all occurrences of the duplicate.

-------------------------------------------------------

 */
class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode* dummy = new ListNode(0);
        dummy->next = head;

        ListNode* prev = dummy;
        ListNode* curr = head;

        while (curr) {
            if (curr->next && curr->val == curr->next->val) {
                int duplicate = curr->val;

                while (curr && curr->val == duplicate)
                    curr = curr->next;

                prev->next = curr;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        return dummy->next;
    }
};