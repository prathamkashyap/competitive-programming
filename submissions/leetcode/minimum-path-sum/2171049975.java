/*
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
*/

class Solution {
    public int minPathSum(int[][] grid) {
        int m = grid.length;
        int n = grid[0].length;

        int[] dp = new int[n];
        dp[0] = grid[0][0];

        for (int j = 1; j < n; j++)
            dp[j] = dp[j - 1] + grid[0][j];

        for (int i = 1; i < m; i++) {
            dp[0] += grid[i][0];

            for (int j = 1; j < n; j++) {
                dp[j] = grid[i][j] +
                        Math.min(dp[j], dp[j - 1]);
            }
        }

        return dp[n - 1];
    }
}