/*
-------------------------------------------------------
Problem 62. Unique Paths

Approach : Dynamic Programming + Space Optimization
Pattern  : Grid DP

Time      : O(m * n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
To reach any cell, the robot can only come from above
or from the left.

Therefore:

    dp[j] = dp[j] + dp[j - 1]

Initialize every value to 1 because there is only one
way to reach each cell in the first row.

-------------------------------------------------------
*/

class Solution {
public:
    int uniquePaths(int m, int n) {
        vector<int> dp(n, 1);

        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                dp[j] += dp[j - 1];
            }
        }

        return dp[n - 1];
    }
};