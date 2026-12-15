class Solution {
public:
    int countSpanTree(int n, vector<vector<int>>& edges) {
        if (n == 1) {
            return 1;
        }

        vector<vector<long long>> laplacian(
            n, vector<long long>(n, 0)
        );

        for (auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            laplacian[u][u]++;
            laplacian[v][v]++;
            laplacian[u][v]--;
            laplacian[v][u]--;
        }

        int m = n - 1;

        vector<vector<long long>> mat(
            m, vector<long long>(m)
        );

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < m; j++) {
                mat[i][j] = laplacian[i][j];
            }
        }

        long long prev = 1;
        long long sign = 1;

        for (int k = 0; k < m - 1; k++) {
            if (mat[k][k] == 0) {
                int row = k + 1;

                while (row < m && mat[row][k] == 0) {
                    row++;
                }

                if (row == m) {
                    return 0;
                }

                swap(mat[k], mat[row]);
                sign = -sign;
            }

            long long pivot = mat[k][k];

            for (int i = k + 1; i < m; i++) {
                for (int j = k + 1; j < m; j++) {
                    mat[i][j] = (
                        mat[i][j] * pivot -
                        mat[i][k] * mat[k][j]
                    ) / prev;
                }
            }

            for (int i = k + 1; i < m; i++) {
                mat[i][k] = 0;
            }

            prev = pivot;
        }

        long long ans = sign * mat[m - 1][m - 1];

        return static_cast<int>(ans);
    }
};