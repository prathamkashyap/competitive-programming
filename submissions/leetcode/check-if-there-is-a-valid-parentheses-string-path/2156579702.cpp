/*
-------------------------------------------------------
Problem 2267. Check if There Is a Valid Parentheses
String Path

Approach : DFS + Memoization
Pattern  : Grid DP, DFS, Backtracking

Time      : O(m * n * (m + n))
Aux Space : O(m * n * (m + n))
Output    : O(1)

Key Insight:
The state is:

    (row, col, balance)

where balance is the number of '(' minus the number
of ')' encountered on the path.

For a valid parentheses string:
- balance must never become negative.
- balance must be 0 at the destination.

From each cell, recursively try moving right or down.
Memoize each state to avoid recalculating the same
position and balance combination.

Additional pruning:
- Total path length must be even.
- Start must contain '('.
- End must contain ')'.
- Current balance cannot exceed the number of cells
  remaining, since every remaining cell can decrease
  the balance by at most 1.

-------------------------------------------------------
*/

class Solution {
public:
    int m, n;
    vector<vector<vector<int>>> memo;

    bool dfs(int row, int col, int balance,
             vector<vector<char>>& grid) {

        if (row >= m || col >= n)
            return false;

        if (grid[row][col] == '(')
            balance++;
        else
            balance--;

        if (balance < 0)
            return false;

        int remaining = (m - 1 - row) + (n - 1 - col);

        if (balance > remaining)
            return false;

        if (row == m - 1 && col == n - 1)
            return balance == 0;

        if (memo[row][col][balance] != -1)
            return memo[row][col][balance];

        bool down = dfs(row + 1, col, balance, grid);
        bool right = dfs(row, col + 1, balance, grid);

        return memo[row][col][balance] = down || right;
    }

    bool hasValidPath(vector<vector<char>>& grid) {
        m = grid.size();
        n = grid[0].size();

        int length = m + n - 1;

        if (length % 2 == 1)
            return false;

        if (grid[0][0] == ')' || grid[m - 1][n - 1] == '(')
            return false;

        memo.assign(
            m,
            vector<vector<int>>(
                n,
                vector<int>(length + 1, -1)
            )
        );

        return dfs(0, 0, 0, grid);
    }
};