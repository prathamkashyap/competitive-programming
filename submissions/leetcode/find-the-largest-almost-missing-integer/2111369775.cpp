class Solution {
public:
    int largestInteger(vector<int>& nums, int k) {
        unordered_map<int, int> count;
        int n = nums.size();

        for (int i = 0; i <= n - k; i++) {
            unordered_set<int> seen;

            for (int j = i; j < i + k; j++) {
                seen.insert(nums[j]);
            }

            for (int x : seen) {
                count[x]++;
            }
        }

        int ans = -1;

        for (auto& [x, freq] : count) {
            if (freq == 1)
                ans = max(ans, x);
        }

        return ans;
    }
};

/*
-------------------------------------------------------
Problem 3471. Find the Largest Almost Missing Integer

Approach : Sliding Window + Hashing
Pattern  : Sliding Window, Set, Frequency Counting

Time      : O((n - k + 1) * k)
Aux Space : O(n)

Key Insight:
An integer must be counted once for every length-k subarray
that contains it. Therefore, use a set for each window to
avoid counting the same integer multiple times within that
window. The largest integer whose window frequency is exactly
1 is the answer.

-------------------------------------------------------
*/