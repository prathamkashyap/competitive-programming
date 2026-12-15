class Solution {
    public int countPyramids(int[][] grid) {
        int m = grid.length;
        int n = grid[0].length;
        long total = 0;

        // 1. Regular pyramids (apex at top, expanding downward)
        int[][] dp = new int[m][n];
        for (int r = m - 1; r >= 0; r--) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    if (r + 1 < m && c - 1 >= 0 && c + 1 < n) {
                        int minSub = Math.min(dp[r + 1][c - 1], Math.min(dp[r + 1][c], dp[r + 1][c + 1]));
                        dp[r][c] = 1 + minSub;
                    } else {
                        dp[r][c] = 1;
                    }
                    total += dp[r][c] - 1;
                }
            }
        }

        // 2. Inverse pyramids (apex at bottom, expanding upward)
        int[][] inv = new int[m][n];
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    if (r - 1 >= 0 && c - 1 >= 0 && c + 1 < n) {
                        int minSub = Math.min(inv[r - 1][c - 1], Math.min(inv[r - 1][c], inv[r - 1][c + 1]));
                        inv[r][c] = 1 + minSub;
                    } else {
                        inv[r][c] = 1;
                    }
                    total += inv[r][c] - 1;
                }
            }
        }

        return (int) total;
    }
}
