class Solution {
public:
    void dfs(vector<vector<char>>& board, int i, int j) {
        int m = board.size();
        int n = board[0].size();

        if (i < 0 || i >= m || j < 0 || j >= n || board[i][j] != 'O')
            return;

        board[i][j] = '#';

        dfs(board, i + 1, j);
        dfs(board, i - 1, j);
        dfs(board, i, j + 1);
        dfs(board, i, j - 1);
    }

    void solve(vector<vector<char>>& board) {
        int m = board.size();
        int n = board[0].size();

        // Mark boundary-connected O's as safe
        for (int i = 0; i < m; i++) {
            dfs(board, i, 0);
            dfs(board, i, n - 1);
        }

        for (int j = 0; j < n; j++) {
            dfs(board, 0, j);
            dfs(board, m - 1, j);
        }

        // Flip surrounded regions and restore safe regions
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == 'O')
                    board[i][j] = 'X';
                else if (board[i][j] == '#')
                    board[i][j] = 'O';
            }
        }
    }
};

/*
-------------------------------------------------------
Problem 130. Surrounded Regions

Approach : Boundary DFS
Pattern  : Matrix, Graph Traversal, DFS

Time      : O(m × n)
Aux Space : O(m × n)
Output    : O(1)

Key Insight:
Instead of finding surrounded regions directly, find all
'O' cells connected to the boundary. These cells cannot be
surrounded, so mark them as safe. Every remaining 'O' must
be surrounded and can therefore be changed to 'X'.

-------------------------------------------------------
*/