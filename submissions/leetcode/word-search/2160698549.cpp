class Solution {
public:
    bool dfs(vector<vector<char>>& board, string& word,
             int i, int j, int index) {
        
        if (index == word.size())
            return true;

        int m = board.size();
        int n = board[0].size();

        if (i < 0 || i >= m || j < 0 || j >= n)
            return false;

        if (board[i][j] != word[index])
            return false;

        char temp = board[i][j];
        board[i][j] = '#';

        bool found = dfs(board, word, i + 1, j, index + 1) ||
                     dfs(board, word, i - 1, j, index + 1) ||
                     dfs(board, word, i, j + 1, index + 1) ||
                     dfs(board, word, i, j - 1, index + 1);

        board[i][j] = temp;

        return found;
    }

    bool exist(vector<vector<char>>& board, string word) {
        int m = board.size();
        int n = board[0].size();

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (dfs(board, word, i, j, 0))
                    return true;
            }
        }

        return false;
    }
};

/*

-------------------------------------------------------
Problem 79. Word Search

Approach : DFS + Backtracking
Pattern  : Matrix, DFS, Backtracking

Time      : O(m × n × 4^L)
Aux Space : O(L)

Key Insight:
Start DFS from every cell that matches the first character
of the word. At every step, explore the four adjacent
cells. Temporarily mark the current cell as visited so it
cannot be reused in the same path, then restore it while
backtracking.

-------------------------------------------------------

*/