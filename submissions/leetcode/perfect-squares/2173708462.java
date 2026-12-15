/*
-------------------------------------------------------
Problem 279. Perfect Squares

Approach : Dynamic Programming
Pattern  : Unbounded Knapsack

Time      : O(n * sqrt(n))
Aux Space : O(n)
Output    : Minimum number of perfect squares

Key Insight:
For every number i, try all perfect squares j*j <= i.

dp[i] = min(dp[i], 1 + dp[i - j*j])

-------------------------------------------------------
*/

class Solution {
    public int numSquares(int n) {
        int[] dp = new int[n + 1];

        for (int i = 1; i <= n; i++) {
            dp[i] = n + 1;

            for (int j = 1; j * j <= i; j++) {
                dp[i] = Math.min(dp[i], 1 + dp[i - j * j]);
            }
        }

        return dp[n];
    }
}