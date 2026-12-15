/*
-------------------------------------------------------
Problem 1477. Find Two Non-overlapping Sub-arrays Each
With Target Sum

Approach : Sliding Window + Dynamic Programming
Pattern  : Two Pointers, Prefix DP, Non-overlapping
           Subarrays

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Since all array elements are positive, use a sliding
window to find every subarray with sum == target.

best[i] stores the minimum length of a valid subarray
completely contained in indices [0, i - 1].

For a target-sum subarray [left, right], the previous
subarray must end before left, so the best possible
previous length is best[left].

Candidate:
    best[left] + (right - left + 1)

-------------------------------------------------------
*/

class Solution {
public:
    int minSumOfLengths(vector<int>& arr, int target) {
        int n = arr.size();
        const int INF = 1e9;

        vector<int> best(n + 1, INF);

        int left = 0;
        int sum = 0;
        int ans = INF;

        for (int right = 0; right < n; right++) {
            sum += arr[right];

            while (sum > target) {
                sum -= arr[left++];
            }

            best[right + 1] = best[right];

            if (sum == target) {
                int len = right - left + 1;

                if (best[left] != INF)
                    ans = min(ans, best[left] + len);

                best[right + 1] = min(best[right + 1], len);
            }
        }

        return ans == INF ? -1 : ans;
    }
};