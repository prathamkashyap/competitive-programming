class Solution {
public:
    void dfs(vector<vector<char>>& grid, int r, int c) {
        int m = grid.size();
        int n = grid[0].size();

        if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] == '0')
            return;

        grid[r][c] = '0';

        dfs(grid, r+1, c);
        dfs(grid, r-1, c);
        dfs(grid, r, c+1);
        dfs(grid, r, c-1);
    }

    int numIslands(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int islands = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1') {
                    islands++;
                    dfs(grid, i, j);
                }
            }
        }   

        return islands;
    }
};

/*

-------------------------------------------------------
Problem 200. Number of Islands

Approach : Depth-First Search (DFS)
Pattern  : Graph Traversal, Matrix

Time      : O(m × n)
Aux Space : O(m × n)
Output    : O(1)

Key Insight:
Traverse every cell in the grid. When an unvisited land
cell ('1') is found, it marks the start of a new
island. Perform DFS to visit and mark all connected
land cells as water ('0'), ensuring the same island is
counted only once.

-------------------------------------------------------

*/