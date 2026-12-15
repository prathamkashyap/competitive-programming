"""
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
"""

class Solution:
    def numSquares(self, n: int) -> int:
        dp = [n + 1] * (n + 1)
        dp[0] = 0

        for i in range(1, n + 1):
            j = 1

            while j * j <= i:
                dp[i] = min(dp[i], 1 + dp[i - j * j])
                j += 1

        return dp[n]