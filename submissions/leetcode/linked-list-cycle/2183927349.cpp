/*
-------------------------------------------------------
Problem : 141. Linked List Cycle
Approach: Floyd's Cycle Detection
Pattern : Linked List / Fast and Slow Pointers

Time      : O(n)
Aux Space : O(1)

Key Insight:
If a cycle exists, fast and slow will eventually
meet. If fast reaches nullptr, no cycle exists.
-------------------------------------------------------
*/

class Solution {
public:
    bool hasCycle(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast) {
                return true;
            }
        }

        return false;
    }
};