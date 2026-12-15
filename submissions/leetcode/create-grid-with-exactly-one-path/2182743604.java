/*
-------------------------------------------------------
Problem : 3963. Create Grid With Exactly One Path
Approach: Greedy Construction
Pattern : Grid Construction

Time      : O(m * n)
Aux Space : O(m * n), including the output grid

Key Insight:
Open the first row and the last column.
Every other cell remains blocked, forcing a unique
path: right across the first row, then down.
-------------------------------------------------------
*/

import java.util.Arrays;

class Solution {
    public String[] createGrid(int m, int n) {
        char[][] grid = new char[m][n];

        for (int i = 0; i < m; i++) {
            Arrays.fill(grid[i], '#');
        }

        Arrays.fill(grid[0], '.');

        for (int i = 0; i < m; i++) {
            grid[i][n - 1] = '.';
        }

        String[] result = new String[m];

        for (int i = 0; i < m; i++) {
            result[i] = new String(grid[i]);
        }

        return result;
    }
}