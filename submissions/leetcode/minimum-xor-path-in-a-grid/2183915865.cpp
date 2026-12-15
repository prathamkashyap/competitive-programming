/*
-------------------------------------------------------
Problem : 3882. Minimum XOR Path in a Grid
Approach: Dynamic Programming + Bit Manipulation
Pattern : Grid DP / Reachable States

Time      : O(m * n * 1024)
Aux Space : O(n * 1024)

Key Insight:
Track every reachable XOR value at each cell.
A larger intermediate XOR can produce a smaller final
XOR, so storing only the minimum is insufficient.
-------------------------------------------------------
*/

#include <vector>

using namespace std;

class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        const int LIMIT = 1024;

        vector<vector<unsigned char>> dp(
            n, vector<unsigned char>(LIMIT, 0)
        );

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int val = grid[i][j];

                vector<unsigned char> cur(LIMIT, 0);

                if (i == 0 && j == 0) {
                    cur[val] = 1;
                } else {
                    for (int x = 0; x < LIMIT; x++) {
                        // Reach this cell from above.
                        if (i > 0 && dp[j][x]) {
                            cur[x ^ val] = 1;
                        }

                        // Reach this cell from the left.
                        if (j > 0 && dp[j - 1][x]) {
                            cur[x ^ val] = 1;
                        }
                    }
                }

                dp[j].swap(cur);
            }
        }

        for (int x = 0; x < LIMIT; x++) {
            if (dp[n - 1][x]) {
                return x;
            }
        }

        return -1;
    }
};