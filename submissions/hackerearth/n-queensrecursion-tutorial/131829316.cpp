#include <iostream>
#include <vector>

using namespace std;

bool solveNQueens(int row, int n, vector<vector<int>>& board,
                  vector<int>& col, vector<int>& d1, vector<int>& d2) {
    if (row == n)
        return true;

    for (int c = 0; c < n; ++c) {
        int x = row - c + n - 1;
        int y = row + c;

        if (col[c] || d1[x] || d2[y])
            continue;

        board[row][c] = 1;
        col[c] = 1;
        d1[x] = 1;
        d2[y] = 1;

        if (solveNQueens(row + 1, n, board, col, d1, d2))
            return true;

        board[row][c] = 0;
        col[c] = 0;
        d1[x] = 0;
        d2[y] = 0;
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> board(n, vector<int>(n, 0));
    vector<int> col(n, 0);
    vector<int> d1(2 * n - 1, 0);
    vector<int> d2(2 * n - 1, 0);

    if (!solveNQueens(0, n, board, col, d1, d2)) {
        cout << "Not possible";
        return 0;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << board[i][j];
            if (j + 1 < n)
                cout << ' ';
        }
        cout << '\n';
    }

    return 0;
}