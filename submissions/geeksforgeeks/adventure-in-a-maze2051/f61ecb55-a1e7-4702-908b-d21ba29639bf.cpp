class Solution {
public:
    vector<int> findWays(vector<vector<int>>& grid) {
        int n = grid.size();
        const int MOD = 1000000007;

        vector<int> ways(n, 0);
        vector<int> best(n, -1);

        ways[0] = 1;
        best[0] = grid[0][0];

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == 0 && j == 0)
                    continue;

                long long cnt = 0;
                int mx = -1;

                if (j > 0 && (grid[i][j - 1] == 1 || grid[i][j - 1] == 3)) {
                    cnt = ways[j - 1];
                    if (best[j - 1] != -1)
                        mx = max(mx, best[j - 1] + grid[i][j]);
                }

                if (i > 0 && (grid[i - 1][j] == 2 || grid[i - 1][j] == 3)) {
                    cnt = (cnt + ways[j]) % MOD;
                    if (best[j] != -1)
                        mx = max(mx, best[j] + grid[i][j]);
                }

                ways[j] = cnt;
                best[j] = mx;
            }
        }

        return {ways[n - 1], best[n - 1] == -1 ? 0 : best[n - 1]};
    }
};