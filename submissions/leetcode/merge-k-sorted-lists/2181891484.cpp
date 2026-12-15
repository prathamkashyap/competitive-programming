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
Problem : 23. Merge k Sorted Lists
Approach: Min-Heap / Priority Queue
Pattern : Linked List / K-Way Merge

Time      : O(N log k)
Aux Space : O(k)

Key Insight:
Keep the smallest available node from each list
in a min-heap. Extract the minimum, append it to
the result, and insert its next node if available.
-------------------------------------------------------
*/

#include <vector>
#include <queue>
#include <functional>

using namespace std;

class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        auto cmp = [](ListNode* a, ListNode* b) {
            return a->val > b->val;
        };

        priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq(cmp);

        for (ListNode* node : lists) {
            if (node != nullptr) {
                pq.push(node);
            }
        }

        ListNode dummy(0);
        ListNode* curr = &dummy;

        while (!pq.empty()) {
            ListNode* node = pq.top();
            pq.pop();

            curr->next = node;
            curr = curr->next;

            if (node->next != nullptr) {
                pq.push(node->next);
            }
        }

        curr->next = nullptr;

        return dummy.next;
    }
};