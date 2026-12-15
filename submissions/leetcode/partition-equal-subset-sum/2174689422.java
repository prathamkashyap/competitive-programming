/*
-------------------------------------------------------
Problem 416. Partition Equal Subset Sum

Approach : Dynamic Programming
Pattern  : 0/1 Knapsack, Subset Sum

Time      : O(n * target)
Aux Space : O(target)

Key Insight:
The total sum must be even.

Find whether a subset has sum total / 2.
Iterate sums backward to use each number only once.

-------------------------------------------------------
*/

class Solution {
    public boolean canPartition(int[] nums) {
        int total = 0;

        for (int x : nums) {
            total += x;
        }

        if (total % 2 != 0) {
            return false;
        }

        int target = total / 2;
        boolean[] dp = new boolean[target + 1];
        dp[0] = true;

        for (int x : nums) {
            for (int s = target; s >= x; s--) {
                dp[s] = dp[s] || dp[s - x];
            }

            if (dp[target]) {
                return true;
            }
        }

        return dp[target];
    }
}