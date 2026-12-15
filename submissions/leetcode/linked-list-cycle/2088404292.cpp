/*

-------------------------------------------------------
Problem 141. Linked List Cycle

Approach : Floyd's Cycle Detection (Tortoise & Hare)
Pattern  : Fast & Slow Pointers, Linked List

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Use two pointers moving at different speeds:
- Slow moves one step at a time.
- Fast moves two steps at a time.
If a cycle exists, they will eventually meet.
If the fast pointer reaches NULL, no cycle exists.

-------------------------------------------------------

*/

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode(int x) : val(x), next(NULL) {}
 * };
 */
class Solution {
public:
    bool hasCycle(ListNode *head) {
        ListNode* fast = head;
        ListNode* slow = head;

        while (fast != NULL && fast->next != NULL) { // NULL pointer exception possible here if condition 2 is stated before condition 1
            slow = slow->next;
            fast = fast->next->next;

            if (fast == slow) {
                return true;
            }
        }

        return false;
    }
};