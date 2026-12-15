class Solution {
public:
    int count = 0;

    void solve(int row, int n, vector<bool>& col, vector<bool>& diag1, vector<bool>& diag2) {
        if (row == n) {
            count++;
            return;
        }

        for (int c = 0; c < n; c++) {
            if (col[c] || diag1[row + c] || diag2[row - c + n - 1])
                continue;
            
            col[c] = true;
            diag1[row + c] = true;
            diag2[row - c + n - 1] = true;

            solve(row + 1, n, col, diag1, diag2);
            col[c] = false;
            diag1[row + c] = false;
            diag2[row - c + n - 1] = false;
        }
    }

    int totalNQueens(int n) {
        count = 0;

        vector<bool> col(n, false);
        vector<bool> diag1(2*n-1, false);
        vector<bool> diag2(2*n-1, false);

        solve(0, n, col, diag1, diag2);

        return count;
    }
};

/*
-------------------------------------------------------
Problem 52. N-Queens II

Approach : Backtracking + Constraint Checking
Pattern  : DFS, Backtracking, Matrix, Constraint Search

Time      : O(N!)
Aux Space : O(N)

Key Insight:
Place exactly one queen in each row. For every row,
try every column and reject positions whose column or
diagonals are already occupied. The three boolean arrays
allow constant-time conflict checking.

-------------------------------------------------------
*/