"""
-------------------------------------------------------
Problem 62. Unique Paths

Approach : Dynamic Programming + Space Optimization
Pattern  : Grid DP, 1D DP

Time      : O(m * n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
The robot can reach a cell only from above or from
the left.

    dp[j] = dp[j] + dp[j - 1]

Initialize every position to 1 because there is only
one way to reach any cell in the first row.

-------------------------------------------------------
"""

class Solution:
    def uniquePaths(self, m: int, n: int) -> int:
        dp = [1] * n

        for i in range(1, m):
            for j in range(1, n):
                dp[j] += dp[j - 1]

        return dp[n - 1]