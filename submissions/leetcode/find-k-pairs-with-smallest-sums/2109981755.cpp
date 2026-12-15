class Solution {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1,
                                       vector<int>& nums2,
                                       int k) {
        vector<vector<int>> result;

        using T = tuple<int, int, int>;
        priority_queue<T, vector<T>, greater<T>> minHeap;

        int m = nums1.size();
        int n = nums2.size();

        // Start with the smallest pair from each row.
        for (int i = 0; i < min(m, k); i++) {
            minHeap.push({nums1[i] + nums2[0], i, 0});
        }

        while (!minHeap.empty() && result.size() < k) {
            auto [sum, i, j] = minHeap.top();
            minHeap.pop();

            result.push_back({nums1[i], nums2[j]});

            // Move to the next pair in the same row.
            if (j + 1 < n) {
                minHeap.push({
                    nums1[i] + nums2[j + 1],
                    i,
                    j + 1
                });
            }
        }

        return result;
    }
};

/*
-------------------------------------------------------
Problem 373. Find K Pairs with Smallest Sums

Approach : Min Heap + Sorted Arrays
Pattern  : Heap, Two Sorted Arrays, K-Way Merge

Time      : O(k log(min(k, m)))
Aux Space : O(min(k, m))

Key Insight:
Treat each nums1[i] as the start of a sorted row:
nums1[i]+nums2[0], nums1[i]+nums2[1], ...
Put the first pair from each relevant row into a min heap.
Whenever the smallest pair is removed, insert the next pair
from that same row.
-------------------------------------------------------
*/