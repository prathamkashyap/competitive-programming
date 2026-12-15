/*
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
*/

class Solution {
    public int uniquePaths(int m, int n) {
        int[] dp = new int[n];
        Arrays.fill(dp, 1);

        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                dp[j] += dp[j - 1];
            }
        }

        return dp[n - 1];
    }
}