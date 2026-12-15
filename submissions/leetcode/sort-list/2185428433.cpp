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
Problem : 148. Sort List
Approach: Bottom-Up Merge Sort
Pattern : Linked List / Divide and Conquer

Time      : O(n log n)
Aux Space : O(1)

Key Insight:
Repeatedly merge adjacent sorted sublists.
Double the sublist size after every pass.
Iterative merging avoids recursion stack space.
-------------------------------------------------------
*/

class Solution {
private:
    ListNode* split(ListNode* head, int size) {
        if (head == nullptr) {
            return nullptr;
        }

        for (int i = 1; i < size && head->next != nullptr; i++) {
            head = head->next;
        }

        ListNode* next = head->next;
        head->next = nullptr;

        return next;
    }

public:
    ListNode* sortList(ListNode* head) {
        if (head == nullptr || head->next == nullptr) {
            return head;
        }

        int n = 0;
        ListNode* curr = head;

        while (curr != nullptr) {
            n++;
            curr = curr->next;
        }

        ListNode dummy(0);
        dummy.next = head;

        for (int size = 1; size < n; size *= 2) {
            ListNode* prev = &dummy;
            curr = dummy.next;

            while (curr != nullptr) {
                ListNode* left = curr;
                ListNode* right = split(left, size);

                curr = split(right, size);

                while (left != nullptr && right != nullptr) {
                    if (left->val <= right->val) {
                        prev->next = left;
                        left = left->next;
                    } else {
                        prev->next = right;
                        right = right->next;
                    }

                    prev = prev->next;
                }

                prev->next = (left != nullptr) ? left : right;

                while (prev->next != nullptr) {
                    prev = prev->next;
                }
            }
        }

        return dummy.next;
    }
};