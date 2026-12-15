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
// class Solution {
// public:
//     ListNode* mergeKLists(vector<ListNode*>& lists) {
        
//     }
// };
class Solution {
public:
    // Comparator for priority queue to create min-heap
    struct CompareNodes {
        bool operator()(ListNode* a, ListNode* b) {
            return a->val > b->val;
        }
    };
    
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        // Create a min-heap priority queue
        priority_queue<ListNode*, vector<ListNode*>, CompareNodes> minHeap;
        
        // Push the head of each list into the min-heap
        for (ListNode* list : lists) {
            if (list) minHeap.push(list);
        }
        
        // Dummy node to simplify list construction
        ListNode* dummy = new ListNode(0);
        ListNode* tail = dummy;
        
        // Process nodes from min-heap
        while (!minHeap.empty()) {
            // Get the minimum node
            ListNode* minNode = minHeap.top();
            minHeap.pop();
            
            // Add to result list
            tail->next = minNode;
            tail = tail->next;
            
            // If minNode has next, push to heap
            if (minNode->next) {
                minHeap.push(minNode->next);
            }
        }
        
        return dummy->next;
    }
};
