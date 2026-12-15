/*
-------------------------------------------------------
Problem 994. Rotting Oranges

Approach : Multi-Source Breadth-First Search
Pattern  : Grid, BFS, Shortest Path

Time      : O(m * n)
Aux Space : O(m * n)
Output    : O(1)

Key Insight:
All initially rotten oranges must spread simultaneously,
so put them all into the queue before starting BFS.

Each BFS level represents one minute.

Whenever a rotten orange reaches a fresh orange:
- Mark it rotten
- Decrease the fresh count
- Add it to the queue

If all fresh oranges become rotten, return the number
of minutes. Otherwise, return -1.

-------------------------------------------------------
*/

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        queue<pair<int, int>> q;
        int fresh = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 2)
                    q.push({i, j});
                else if (grid[i][j] == 1)
                    fresh++;
            }
        }

        int minutes = 0;

        int directions[5] = {-1, 0, 1, 0, -1};

        while (!q.empty() && fresh > 0) {
            int size = q.size();

            while (size--) {
                auto [row, col] = q.front();
                q.pop();

                for (int d = 0; d < 4; d++) {
                    int newRow = row + directions[d];
                    int newCol = col + directions[d + 1];

                    if (newRow < 0 || newRow >= m ||
                        newCol < 0 || newCol >= n ||
                        grid[newRow][newCol] != 1) {
                        continue;
                    }

                    grid[newRow][newCol] = 2;
                    fresh--;

                    q.push({newRow, newCol});
                }
            }

            minutes++;
        }

        return fresh == 0 ? minutes : -1;
    }
};