/*
-------------------------------------------------------
Problem 2542. Maximum Subsequence Score

Approach : Sorting + Min-Heap
Pattern  : Greedy, Heap

Time      : O(n log n + n log k)
Aux Space : O(n + k)
Output    : O(1)

Key Insight:
Pair nums1[i] with nums2[i] and sort all pairs in
descending order of nums2.

While processing the pairs:
- The current nums2 is the minimum nums2 among all
  processed elements.
- Keep the k largest nums1 values using a min-heap.
- Once the heap contains k elements, calculate:

    score = sum(nums1) * current nums2

Take the maximum score obtained.

-------------------------------------------------------
*/

class Solution {
public:
    long long maxScore(vector<int>& nums1, vector<int>& nums2, int k) {
        int n = nums1.size();

        vector<pair<int, int>> pairs;

        for (int i = 0; i < n; i++)
            pairs.push_back({nums2[i], nums1[i]});

        sort(pairs.begin(), pairs.end(), greater<pair<int, int>>());

        priority_queue<int, vector<int>, greater<int>> pq;

        long long sum = 0;
        long long ans = 0;

        for (auto [num2, num1] : pairs) {
            pq.push(num1);
            sum += num1;

            if (pq.size() > k) {
                sum -= pq.top();
                pq.pop();
            }

            if (pq.size() == k)
                ans = max(ans, sum * num2);
        }

        return ans;
    }
};