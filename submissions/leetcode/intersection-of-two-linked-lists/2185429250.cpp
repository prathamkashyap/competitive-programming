/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode(int x) : val(x), next(NULL) {}
 * };
 */
/*
-------------------------------------------------------
Problem : 160. Intersection of Two Linked Lists
Approach: Two Pointers / Pointer Switching
Pattern : Linked List

Time      : O(m + n)
Aux Space : O(1)

Key Insight:
When a pointer reaches the end of one list, redirect
it to the head of the other list. Both pointers travel
the same total distance and meet at the intersection.
-------------------------------------------------------
*/

class Solution {
public:
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        ListNode* pA = headA;
        ListNode* pB = headB;

        while (pA != pB) {
            pA = (pA == nullptr) ? headB : pA->next;
            pB = (pB == nullptr) ? headA : pB->next;
        }

        return pA;
    }
};