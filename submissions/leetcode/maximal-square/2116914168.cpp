class Solution {
public:
    int maximalSquare(vector<vector<char>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();

        vector<int> dp(n + 1, 0);
        int maxSide = 0;

        for (int i = 1; i <= m; i++) {
            int prev = 0;

            for (int j = 1; j <= n; j++) {
                int temp = dp[j];

                if (matrix[i - 1][j - 1] == '1') {
                    dp[j] = 1 + min({
                        dp[j],      // Top
                        dp[j - 1],  // Left
                        prev        // Top-left
                    });

                    maxSide = max(maxSide, dp[j]);
                } else {
                    dp[j] = 0;
                }

                prev = temp;
            }
        }

        return maxSide * maxSide;
    }
};

/*
-------------------------------------------------------
Problem 221. Maximal Square

Approach : Dynamic Programming (Space Optimized)
Pattern  : 2D DP

Time      : O(m * n)
Aux Space : O(n)

Key Insight:
For a cell containing '1', the largest square ending at
that cell depends on three neighboring states:

    dp[j]       → top
    dp[j - 1]   → left
    prev        → top-left diagonal

Therefore:

    dp[j] = 1 + min(top, left, diagonal)

If the current cell is '0', no square can end there:

    dp[j] = 0

Only the previous row and current row are required,
so the 2D DP table can be compressed into one array.

-------------------------------------------------------
*/