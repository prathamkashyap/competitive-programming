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
    ListNode* deleteMiddle(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return nullptr;
        }

        ListNode* slow = head;
        ListNode* fast = head;
        ListNode* previous = nullptr;

        while (fast != nullptr && fast->next != nullptr) {
            previous = slow;
            slow = slow->next;
            fast = fast->next->next;
        }

        previous->next = slow->next;

        return head;
    }
};

/*
-------------------------------------------------------
Problem 2095. Delete the Middle Node of a Linked List

Approach : Fast and Slow Pointers
Pattern  : Linked List, Two Pointers

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
The slow pointer moves one step while the fast pointer
moves two steps.

When fast reaches the end, slow points to the middle
node and previous points to the node before it.

Skipping slow removes the middle node in-place.

-------------------------------------------------------
*/
