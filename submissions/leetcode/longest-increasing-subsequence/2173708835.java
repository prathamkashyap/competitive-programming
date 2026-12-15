// -------------------------------------------------------
// Problem 300. Longest Increasing Subsequence

// Approach : Dynamic Programming
// Pattern  : DP

// Time      : O(n²)
// Aux Space : O(n)
// Output    : O(1)

// Key Insight:
// Let dp[i] denote the length of the longest increasing
// subsequence ending at index i. For each element, check
// all previous elements and extend the longest valid
// subsequence where nums[j] < nums[i].

// -------------------------------------------------------

class Solution {
    public int lengthOfLIS(int[] nums) {
        int n = nums.length;
        int[] dp = new int[n];
        Arrays.fill(dp, 1);
        int maxLen = 1;

        for (int i=1; i<n; i++) {
            for (int j=0; j<i; j++) {
                if (nums[i] > nums[j]) {
                    dp[i] = Math.max(dp[i], dp[j] + 1);
                }
            }
            maxLen = Math.max(maxLen, dp[i]);
        }
        return maxLen;
    }
}