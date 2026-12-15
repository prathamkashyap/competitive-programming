/*
-------------------------------------------------------
Problem : 1254. Number of Closed Islands
Approach: DFS / Flood Fill
Pattern : Grid Traversal / Connected Components

Time      : O(m * n)
Aux Space : O(m * n)

Key Insight:
An island is closed if none of its land cells touches
the grid boundary. DFS explores and marks the entire
island while checking whether it is closed.
-------------------------------------------------------
*/

#include <vector>

using namespace std;

class Solution {
private:
    int m, n;

    bool dfs(vector<vector<int>>& grid, int r, int c) {
        if (r < 0 || r >= m || c < 0 || c >= n) {
            return false;
        }

        if (grid[r][c] == 1) {
            return true;
        }

        grid[r][c] = 1;  // Mark as visited.

        bool closed = true;

        if (!dfs(grid, r - 1, c)) closed = false;
        if (!dfs(grid, r + 1, c)) closed = false;
        if (!dfs(grid, r, c - 1)) closed = false;
        if (!dfs(grid, r, c + 1)) closed = false;

        return closed;
    }

public:
    int closedIsland(vector<vector<int>>& grid) {
        m = grid.size();
        n = grid[0].size();

        int count = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) {
                    if (dfs(grid, i, j)) {
                        count++;
                    }
                }
            }
        }

        return count;
    }
};