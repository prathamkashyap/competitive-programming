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
    ListNode* oddEvenList(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return head;
        }

        ListNode* odd = head;
        ListNode* even = head->next;
        ListNode* evenHead = even;

        while (even != nullptr && even->next != nullptr) {
            odd->next = even->next;
            odd = odd->next;

            even->next = odd->next;
            even = even->next;
        }

        odd->next = evenHead;
        return head;
    }
};

/*
-------------------------------------------------------
Problem 328. Odd Even Linked List

Approach : Two Pointers
Pattern  : Linked List, In-place Reordering

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Maintain two chains:

1. Odd-indexed nodes
2. Even-indexed nodes

Connect nodes at odd positions together and nodes at
even positions together, then attach the even chain
after the odd chain.

The relative order within both chains is preserved.

-------------------------------------------------------
*/