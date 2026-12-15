/*

-------------------------------------------------------
Problem 1582. Special Positions in a Binary Matrix

Approach : Preprocessing
Pattern  : Matrix

Time      : O(m × n)
Aux Space : O(m + n)
Output    : O(1)

Key Insight:
Precompute the number of 1s in every row and every
column. A cell is a special position if it contains 1
and both its row count and column count are exactly 1.

-------------------------------------------------------

*/

class Solution {
public:
    int numSpecial(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();

        vector<int> rowCount(m, 0);
        vector<int> colCount(n, 0);

        // Count 1s in each row and column
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 1) {
                    rowCount[i]++;
                    colCount[j]++;
                }
            }
        }

        int ans = 0;

        // Check for special positions
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 1 &&
                    rowCount[i] == 1 &&
                    colCount[j] == 1) {
                    ans++;
                }
            }
        }

        return ans;
    }
};