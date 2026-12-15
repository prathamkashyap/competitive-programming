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

