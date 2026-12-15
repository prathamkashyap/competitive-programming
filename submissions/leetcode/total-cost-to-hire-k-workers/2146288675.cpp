/*
-------------------------------------------------------
Problem 2462. Total Cost to Hire K Workers

Approach : Two Min-Heaps
Pattern  : Greedy, Priority Queue, Two Pointers

Time      : O(n log c)
Aux Space : O(c)

Output    : O(1)

Key Insight:
At each session, the worker must be selected from
either the first `candidates` available workers or the
last `candidates` available workers.

Maintain two min-heaps:
- leftHeap  -> candidates from the left
- rightHeap -> candidates from the right

Always hire the cheaper worker.

After hiring, refill the heap from the same side if
unprocessed workers still remain.

-------------------------------------------------------
*/

class Solution {
public:
    long long totalCost(vector<int>& costs, int k, int candidates) {
        int n = costs.size();

        priority_queue<int, vector<int>, greater<int>> leftHeap;
        priority_queue<int, vector<int>, greater<int>> rightHeap;

        int left = 0;
        int right = n - 1;

        for (int i = 0; i < candidates && left <= right; i++)
            leftHeap.push(costs[left++]);

        for (int i = 0; i < candidates && left <= right; i++)
            rightHeap.push(costs[right--]);

        long long total = 0;

        for (int i = 0; i < k; i++) {
            if (rightHeap.empty() ||
                (!leftHeap.empty() && leftHeap.top() <= rightHeap.top())) {

                total += leftHeap.top();
                leftHeap.pop();

                if (left <= right)
                    leftHeap.push(costs[left++]);
            }
            else {
                total += rightHeap.top();
                rightHeap.pop();

                if (left <= right)
                    rightHeap.push(costs[right--]);
            }
        }

        return total;
    }
};