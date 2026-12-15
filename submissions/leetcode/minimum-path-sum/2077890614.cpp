/*

-------------------------------------------------------
Problem 64. Minimum Path Sum

Approach : Dynamic Programming (Bottom-Up)
Pattern  : Grid DP

Time      : O(m × n)
Aux Space : O(1)  (In-place DP)
Output    : O(1)

Alternative:
- Memoization : O(m × n) Time, O(m × n) Space
- Tabulation  : O(m × n) Time, O(m × n) Space

Key Insight:
The minimum cost to reach a cell depends only on the
minimum costs of its top and left neighboring cells.

DP Transition:
grid[i][j] += min(grid[i-1][j], grid[i][j-1])

-------------------------------------------------------

*/

class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        for (int i=1; i<m; i++) {
            grid[i][0] += grid[i-1][0];
        }

        for (int j=1; j<n; j++) {
            grid[0][j] += grid[0][j-1];
        }

        for (int i=1; i<m; i++) {
            for (int j=1; j<n; j++) {
                grid[i][j] += min(grid[i-1][j], grid[i][j-1]);
            }
        }
        return grid[m-1][n-1];
    }
};