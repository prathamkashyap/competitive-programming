/*
-------------------------------------------------------
Problem : 3619. Count Islands With Total Value Divisible by K
Approach: Iterative DFS
Pattern : Grid Traversal / Connected Components

Time      : O(m * n)
Aux Space : O(m * n)

Key Insight:
Explore each positive connected component using a stack.
Accumulate its sum, mark visited cells as zero, and
count the island if its sum is divisible by k.
-------------------------------------------------------
*/

import java.util.ArrayDeque;
import java.util.Deque;

class Solution {
    public int countIslands(int[][] grid, int k) {
        int m = grid.length;
        int n = grid[0].length;

        int[] dr = {-1, 1, 0, 0};
        int[] dc = {0, 0, -1, 1};

        int count = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) {
                    continue;
                }

                long total = grid[i][j];
                Deque<Integer> stack = new ArrayDeque<>();

                stack.push(i * n + j);
                grid[i][j] = 0;

                while (!stack.isEmpty()) {
                    int pos = stack.pop();
                    int r = pos / n;
                    int c = pos % n;

                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d];
                        int nc = c + dc[d];

                        if (nr >= 0 && nr < m &&
                            nc >= 0 && nc < n &&
                            grid[nr][nc] > 0) {

                            total += grid[nr][nc];

                            grid[nr][nc] = 0;
                            stack.push(nr * n + nc);
                        }
                    }
                }

                if (total % k == 0) {
                    count++;
                }
            }
        }

        return count;
    }
}