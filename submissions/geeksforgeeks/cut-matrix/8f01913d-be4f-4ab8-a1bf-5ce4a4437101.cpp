class Solution {
public:
    int findWays(vector<vector<int>>& matrix, int k) {
        const int MOD = 1000000007;

        int n = matrix.size();
        int m = matrix[0].size();

        vector<vector<int>> suffix(n + 1, vector<int>(m + 1, 0));

        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {
                suffix[i][j] = matrix[i][j]
                             + suffix[i + 1][j]
                             + suffix[i][j + 1]
                             - suffix[i + 1][j + 1];
            }
        }

        if (suffix[0][0] == 0)
            return 0;

        if (k == 1)
            return 1;

        vector<vector<int>> rowHas(n, vector<int>(m, 0));
        vector<vector<int>> colHas(n, vector<int>(m, 0));

        for (int i = 0; i < n; i++) {
            for (int j = m - 1; j >= 0; j--) {
                rowHas[i][j] = matrix[i][j];

                if (j + 1 < m)
                    rowHas[i][j] |= rowHas[i][j + 1];
            }
        }

        for (int j = 0; j < m; j++) {
            for (int i = n - 1; i >= 0; i--) {
                colHas[i][j] = matrix[i][j];

                if (i + 1 < n)
                    colHas[i][j] |= colHas[i + 1][j];
            }
        }

        vector<vector<int>> nextRow(n, vector<int>(m, n));
        vector<vector<int>> nextCol(n, vector<int>(m, m));

        for (int j = 0; j < m; j++) {
            int next = n;

            for (int i = n - 1; i >= 0; i--) {
                if (rowHas[i][j])
                    next = i;

                nextRow[i][j] = next;
            }
        }

        for (int i = 0; i < n; i++) {
            int next = m;

            for (int j = m - 1; j >= 0; j--) {
                if (colHas[i][j])
                    next = j;

                nextCol[i][j] = next;
            }
        }

        vector<vector<int>> dp(n, vector<int>(m, 0));
        dp[0][0] = 1;

        for (int cuts = 0; cuts < k - 1; cuts++) {
            vector<vector<int>> ndp(n, vector<int>(m, 0));

            // Horizontal cuts.
            for (int j = 0; j < m; j++) {
                vector<int> diff(n + 1, 0);

                for (int i = 0; i < n; i++) {
                    if (dp[i][j] == 0)
                        continue;

                    int r = nextRow[i][j];

                    if (r + 1 < n) {
                        diff[r + 1] += dp[i][j];

                        if (diff[r + 1] >= MOD)
                            diff[r + 1] -= MOD;

                        diff[n] -= dp[i][j];

                        if (diff[n] < 0)
                            diff[n] += MOD;
                    }
                }

                int cur = 0;

                for (int i = 0; i < n; i++) {
                    cur += diff[i];

                    if (cur >= MOD)
                        cur -= MOD;

                    ndp[i][j] += cur;

                    if (ndp[i][j] >= MOD)
                        ndp[i][j] -= MOD;
                }
            }

            // Vertical cuts.
            for (int i = 0; i < n; i++) {
                vector<int> diff(m + 1, 0);

                for (int j = 0; j < m; j++) {
                    if (dp[i][j] == 0)
                        continue;

                    int c = nextCol[i][j];

                    if (c + 1 < m) {
                        diff[c + 1] += dp[i][j];

                        if (diff[c + 1] >= MOD)
                            diff[c + 1] -= MOD;

                        diff[m] -= dp[i][j];

                        if (diff[m] < 0)
                            diff[m] += MOD;
                    }
                }

                int cur = 0;

                for (int j = 0; j < m; j++) {
                    cur += diff[j];

                    if (cur >= MOD)
                        cur -= MOD;

                    ndp[i][j] += cur;

                    if (ndp[i][j] >= MOD)
                        ndp[i][j] -= MOD;
                }
            }

            dp = move(ndp);
        }

        long long ans = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (suffix[i][j] > 0) {
                    ans += dp[i][j];

                    if (ans >= MOD)
                        ans -= MOD;
                }
            }
        }

        return (int)ans;
    }
};