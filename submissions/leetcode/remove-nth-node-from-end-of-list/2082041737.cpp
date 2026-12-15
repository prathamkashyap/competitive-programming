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
Problem 19. Remove Nth Node From End of List

Approach : Two Pointers
Pattern  : Linked List

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Maintain a gap of n nodes between the fast and slow
pointers. When the fast pointer reaches the end, the
slow pointer is just before the node to be removed.
Using a dummy node simplifies handling the case where
the head itself needs to be deleted.

-------------------------------------------------------

*/

class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(0, head);

        ListNode* fast = &dummy;
        ListNode* slow = &dummy;

        // Move fast pointer n+1 steps ahead
        for (int i=0; i <= n; i++) {
            fast = fast->next;
        }

        // Maintain the gap
        while (fast) {
            fast = fast->next;
            slow = slow->next;
        }

        // Remove the nth node from the end
        slow->next = slow->next->next;

        return dummy.next;
    }
};