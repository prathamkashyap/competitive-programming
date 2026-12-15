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
    ListNode* merge(ListNode* a, ListNode* b) {
        ListNode dummy(0);
        ListNode* curr = &dummy;

        while (a && b) {
            if (a->val <= b->val) {
                curr->next = a;
                a = a->next;
            } else {
                curr->next = b;
                b = b->next;
            }

            curr = curr->next;
        }

        curr->next = a ? a : b;

        return dummy.next;
    }

    ListNode* sortList(ListNode* head) {
        if (!head || !head->next)
            return head;
        
        ListNode* slow = head;
        ListNode* fast = head->next;

        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode* second = slow->next;
        slow->next = nullptr;

        ListNode* left = sortList(head);
        ListNode* right = sortList(second);

        return merge(left, right);
    }
};

/*
-------------------------------------------------------
Problem 148. Sort List

Approach : Merge Sort
Pattern  : Linked List, Divide and Conquer

Time      : O(n log n)
Aux Space : O(log n)
Output    : O(1)

Key Insight:
Split the linked list into two halves using slow and fast
pointers. Recursively sort both halves and merge them.
Merge Sort is suitable for linked lists because merging
can be performed by changing pointers without extra arrays.

-------------------------------------------------------
*/