/*
-------------------------------------------------------
Problem 1926. Nearest Exit from Entrance in Maze

Approach : Breadth-First Search
Pattern  : Grid, BFS, Shortest Path

Time      : O(m * n)
Aux Space : O(m * n)
Output    : O(1)

Key Insight:
Use BFS starting from the entrance because every move
has the same cost.

Process the maze level by level. The first empty cell
reached on the border is the nearest exit.

Mark visited cells as '+' so that they are not visited
again. The entrance is marked immediately, so it cannot
be mistaken for an exit.

-------------------------------------------------------
*/

class Solution {
public:
    int nearestExit(vector<vector<char>>& maze, vector<int>& entrance) {
        int m = maze.size();
        int n = maze[0].size();

        queue<pair<int, int>> q;

        q.push({entrance[0], entrance[1]});
        maze[entrance[0]][entrance[1]] = '+';

        int steps = 0;

        int directions[5] = {-1, 0, 1, 0, -1};

        while (!q.empty()) {
            int size = q.size();
            steps++;

            while (size--) {
                auto [row, col] = q.front();
                q.pop();

                for (int d = 0; d < 4; d++) {
                    int newRow = row + directions[d];
                    int newCol = col + directions[d + 1];

                    if (newRow < 0 || newRow >= m ||
                        newCol < 0 || newCol >= n ||
                        maze[newRow][newCol] != '.') {
                        continue;
                    }

                    if (newRow == 0 || newRow == m - 1 ||
                        newCol == 0 || newCol == n - 1) {
                        return steps;
                    }

                    maze[newRow][newCol] = '+';
                    q.push({newRow, newCol});
                }
            }
        }

        return -1;
    }
};