/*

-------------------------------------------------------
Problem 25. Reverse Nodes in k-Group

Approach : Iterative Reversal
Pattern  : Linked List

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Process the linked list in groups of k nodes. Before
reversing, verify that a complete group of k nodes
exists. Reverse the group in-place and reconnect it to
the previous and next portions of the list. Leave the
remaining nodes unchanged if fewer than k remain.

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
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode dummy(0);
        dummy.next = head;

        ListNode* groupPrev = &dummy;

        while (true) {
            // Find the kth node
            ListNode* kth = groupPrev;
            for (int i = 0; i < k && kth; i++)
                kth = kth->next;

            if (!kth)
                break;

            ListNode* groupNext = kth->next;

            // Reverse the current group
            ListNode* prev = groupNext;
            ListNode* curr = groupPrev->next;

            while (curr != groupNext) {
                ListNode* next = curr->next;
                curr->next = prev;
                prev = curr;
                curr = next;
            }

            // Reconnect the reversed group
            ListNode* temp = groupPrev->next;
            groupPrev->next = kth;
            groupPrev = temp;
        }

        return dummy.next;
    }
};