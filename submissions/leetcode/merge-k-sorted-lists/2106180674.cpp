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
    struct CompareNodes {
        bool operator()(ListNode* a, ListNode* b) {
            return a->val > b->val;
        }
    };

    ListNode* mergeKLists(vector<ListNode*>& lists) {
        priority_queue<ListNode*, vector<ListNode*>, CompareNodes> minHeap;

        for (ListNode* list : lists) {
            if (list)
                minHeap.push(list);
        }

        ListNode dummy(0);
        ListNode* tail = &dummy;

        while (!minHeap.empty()) {
            ListNode* minNode = minHeap.top();
            minHeap.pop();

            tail->next = minNode;
            tail = tail->next;

            if (minNode->next)
                minHeap.push(minNode->next);
        }

        return dummy.next;
    }
};

/*
-------------------------------------------------------
Problem 23. Merge k Sorted Lists

Approach : Min-Heap + Linked List
Pattern  : Priority Queue, Linked List, K-Way Merge

Time      : O(N log k)
Aux Space : O(k)

Key Insight:
At any point, only the smallest unprocessed node from
each list can be the next node in the answer. Put the
head of every non-empty list into a min-heap. Repeatedly
extract the smallest node, append it to the result, and
insert its next node into the heap.

-------------------------------------------------------
*/