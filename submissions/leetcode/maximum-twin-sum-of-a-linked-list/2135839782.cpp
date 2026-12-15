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
    int pairSum(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode* prev = nullptr;
        ListNode* curr = slow;

        while (curr != nullptr) {
            ListNode* nextTemp = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextTemp;
        }

        int maximumTwinSum = 0;

        ListNode* first = head;
        ListNode* second = prev;

        while (second != nullptr) {
            maximumTwinSum = max(maximumTwinSum, first->val + second->val);

            first = first->next;
            second = second->next;
        }

        return maximumTwinSum;
    }
};

/*
-------------------------------------------------------
Problem 2130. Maximum Twin Sum of a Linked List

Approach : Find Middle + Reverse Second Half
Pattern  : Linked List, Fast and Slow Pointers

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
The twin of the node at index i is the node at
index n - 1 - i.

After reversing the second half, twin nodes become
aligned at the same positions in the two halves.

Compare corresponding nodes and track the maximum sum.

-------------------------------------------------------
*/