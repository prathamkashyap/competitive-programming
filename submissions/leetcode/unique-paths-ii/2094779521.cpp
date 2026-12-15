class Solution {
public:
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        int m = obstacleGrid.size();
        int n = obstacleGrid[0].size();

        vector<int> dp(n, 0);
        dp[0] = (obstacleGrid[0][0] == 0);

        for (int i=0; i<m; i++) {
            for (int j=0; j<n; j++) {
                if (obstacleGrid[i][j] == 1) {
                    dp[j] = 0;
                } else if (j > 0) {
                    dp[j] += dp[j-1];
                }
            }
        }
        return dp[n-1];
    }
};

/*

-------------------------------------------------------
Problem 63. Unique Paths II

Approach : Dynamic Programming
Pattern  : Grid DP

Time      : O(m × n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Maintain a one-dimensional DP array where dp[j]
represents the number of unique paths to reach the
current cell in column j. If a cell contains an
obstacle, its path count becomes zero. Otherwise, the
number of paths equals the sum of paths from the cell
above and the cell to the left.

-------------------------------------------------------

*/