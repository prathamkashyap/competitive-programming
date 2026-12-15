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
Problem : 24. Swap Nodes in Pairs
Approach: Iterative Pointer Manipulation
Pattern : Linked List

Time      : O(n)
Aux Space : O(1)

Key Insight:
Rewire pointers to swap adjacent nodes without
changing their values. A dummy node handles swapping
the head with the second node.
-------------------------------------------------------
*/

class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        ListNode dummy(0);
        dummy.next = head;

        ListNode* prev = &dummy;

        while (prev->next != nullptr &&
               prev->next->next != nullptr) {
            ListNode* first = prev->next;
            ListNode* second = first->next;

            first->next = second->next;
            second->next = first;
            prev->next = second;

            prev = first;
        }

        return dummy.next;
    }
};