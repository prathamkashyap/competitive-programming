/*
-------------------------------------------------------
Problem : 3665. Twisted Mirror Path Count
Approach: Dynamic Programming + Space Optimization
Pattern : Grid DP / State Transition

Time      : O(m * n)
Aux Space : O(n)

Key Insight:
down[j] stores paths arriving from above.
right stores paths arriving from the left.

Empty cell: Both directions receive the sum.
Mirror    : Swap the two incoming path counts.

Invalid boundary reflections are naturally discarded.
-------------------------------------------------------
*/

class Solution {
    public int uniquePaths(int[][] grid) {
        final int MOD = 1_000_000_007;

        int m = grid.length;
        int n = grid[0].length;

        int[] down = new int[n];
        down[0] = 1;

        for (int i = 0; i < m; i++) {
            int right = 0;

            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    int temp = right;
                    right = down[j];
                    down[j] = temp;
                } else {
                    int ways = (right + down[j]) % MOD;

                    right = ways;
                    down[j] = ways;
                }
            }
        }

        return down[n - 1];
    }
}