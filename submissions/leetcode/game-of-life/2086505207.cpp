/*

-------------------------------------------------------
Problem 289. Game of Life

Approach : In-Place Simulation (State Encoding)
Pattern  : Matrix Simulation

Time      : O(m × n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Since all cells must be updated simultaneously, encode
both the current and next state in the same cell. Use
temporary values (-1 and 2) to preserve the original
state while computing neighbors, then convert them to
their final values in a second pass.

-------------------------------------------------------

*/

class Solution {
public:
    void gameOfLife(vector<vector<int>>& board) {
        int m = board.size();
        int n = board[0].size();

        vector<pair<int, int>> directions = {
            {-1, -1}, {-1, 0}, {-1, 1},
            { 0, -1},          { 0, 1},
            { 1, -1}, { 1, 0}, { 1, 1}
        };

        // First pass: Encode the next state
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                int liveNeighbors = 0;

                for (auto& [dx, dy] : directions) {
                    int x = i + dx;
                    int y = j + dy;

                    if (x >= 0 && x < m && y >= 0 && y < n &&
                        abs(board[x][y]) == 1) {
                        liveNeighbors++;
                    }
                }

                // Live cell dies
                if (board[i][j] == 1 &&
                    (liveNeighbors < 2 || liveNeighbors > 3)) {
                    board[i][j] = -1;
                }

                // Dead cell becomes live
                if (board[i][j] == 0 && liveNeighbors == 3) {
                    board[i][j] = 2;
                }
            }
        }

        // Second pass: Finalize the states
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == -1)
                    board[i][j] = 0;
                else if (board[i][j] == 2)
                    board[i][j] = 1;
            }
        }
    }
};