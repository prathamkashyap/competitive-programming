/*

-------------------------------------------------------
Problem 86. Partition List

Approach : Two Linked Lists
Pattern  : Linked List

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Traverse the original list once and split the nodes
into two linked lists:
1. Nodes with values less than x.
2. Nodes with values greater than or equal to x.
Finally, connect the two lists while preserving the
relative order of nodes within each partition.

-------------------------------------------------------

*/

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

// Solution 1:
// class Solution {
// public:
//     ListNode* partition(ListNode* head, int x) {
//         ListNode lessDummy(0), greaterDummy(0);
//         ListNode* less = &lessDummy;
//         ListNode* greater = &greaterDummy;
        
//         while (head) {
//             if (head->val < x) {
//                 less->next = head;
//                 less = less->next;
//             } else {
//                 greater->next = head;
//                 greater = greater->next;
//             }
//             head = head->next;
//         }
//         greater->next = nullptr;
//         less->next = greaterDummy.next;
//         return lessDummy.next;
//     }
// };

// Solution 2
class Solution {
public:
    ListNode* partition(ListNode* head, int x) {
        ListNode* slist = new ListNode;
        ListNode* blist = new ListNode;

        ListNode* small = slist;
        ListNode* big = blist;

        while (head) {
            if (head->val < x) {
                small->next = head;
                small = small->next;
            }
            else {
                big->next = head;
                big = big->next;
            }
            head = head->next;
        }

        small->next = blist->next;
        big->next = nullptr;
        return slist->next;
    }
};

