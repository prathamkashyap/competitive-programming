/*
-------------------------------------------------------
Problem : 2. Add Two Numbers
Approach: Linked List Traversal + Carry
Pattern : Linked List / Elementary Addition

Time      : O(max(m, n))
Aux Space : O(1), excluding the output list

Key Insight:
Add corresponding digits along with the carry.
Create a new node for sum % 10 and update the carry
using sum / 10.
-------------------------------------------------------
*/

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy(0);
        ListNode* curr = &dummy;

        int carry = 0;

        while (l1 != nullptr || l2 != nullptr || carry != 0) {
            int sum = carry;

            if (l1 != nullptr) {
                sum += l1->val;
                l1 = l1->next;
            }

            if (l2 != nullptr) {
                sum += l2->val;
                l2 = l2->next;
            }

            carry = sum / 10;
            curr->next = new ListNode(sum % 10);
            curr = curr->next;
        }

        return dummy.next;
    }
};