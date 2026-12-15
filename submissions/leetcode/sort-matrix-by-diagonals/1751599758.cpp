class Solution {
public:
    vector<vector<int>> sortMatrix(vector<vector<int>>& grid) {
        int n = grid.size();

        for (int diff = n - 1; diff >= 0; --diff) {
            vector<int> diag;
            for (int i = diff, j = 0; i < n && j < n; ++i, ++j)
                diag.push_back(grid[i][j]);
            sort(diag.rbegin(), diag.rend());
            for (int i = diff, j = 0, k = 0; i < n && j < n; ++i, ++j, ++k)
                grid[i][j] = diag[k];
        }

        for (int diff = 1; diff < n; ++diff) {
            vector<int> diag;
            for (int i = 0, j = diff; i < n && j < n; ++i, ++j)
                diag.push_back(grid[i][j]);
            sort(diag.begin(), diag.end());
            for (int i = 0, j = diff, k = 0; i < n && j < n; ++i, ++j, ++k)
                grid[i][j] = diag[k];
        }

        return grid;
    }
};
