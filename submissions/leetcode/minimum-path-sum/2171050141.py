"""
-------------------------------------------------------
Problem 64. Minimum Path Sum

Approach : Dynamic Programming + Space Optimization
Pattern  : Grid DP, 1D DP

Time      : O(m * n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
To reach a cell, choose the minimum path sum from
above or from the left.

    dp[j] = grid[i][j] + min(dp[j], dp[j - 1])

Initialize the first row with cumulative sums.
For each subsequent row, update the first column,
then calculate the remaining cells using the recurrence.

-------------------------------------------------------
"""

class Solution:
    def minPathSum(self, grid: list[list[int]]) -> int:
        m = len(grid)
        n = len(grid[0])

        dp = [0] * n
        dp[0] = grid[0][0]

        for j in range(1, n):
            dp[j] = dp[j - 1] + grid[0][j]

        for i in range(1, m):
            dp[0] += grid[i][0]

            for j in range(1, n):
                dp[j] = grid[i][j] + min(dp[j], dp[j - 1])

        return dp[n - 1]