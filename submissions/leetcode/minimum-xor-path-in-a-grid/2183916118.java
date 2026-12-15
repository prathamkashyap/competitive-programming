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

class Solution {
    public int minCost(int[][] grid) {
        int m = grid.length;
        int n = grid[0].length;

        final int LIMIT = 1024;

        boolean[][] dp = new boolean[n][LIMIT];

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int val = grid[i][j];
                boolean[] cur = new boolean[LIMIT];

                if (i == 0 && j == 0) {
                    cur[val] = true;
                } else {
                    boolean[] above = i > 0 ? dp[j] : null;
                    boolean[] left = j > 0 ? dp[j - 1] : null;

                    for (int x = 0; x < LIMIT; x++) {
                        if (above != null && above[x]) {
                            cur[x ^ val] = true;
                        }

                        if (left != null && left[x]) {
                            cur[x ^ val] = true;
                        }
                    }
                }

                dp[j] = cur;
            }
        }

        for (int x = 0; x < LIMIT; x++) {
            if (dp[n - 1][x]) {
                return x;
            }
        }

        return -1;
    }
}