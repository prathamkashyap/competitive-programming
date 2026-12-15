class Solution {
public:
    int longIncPath(vector<vector<int>>& matrix, int n, int m) {
        vector<vector<int>> indegree(n, vector<int>(m, 0));
        vector<vector<int>> dp(n, vector<int>(m, 1));

        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        queue<pair<int, int>> q;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int d = 0; d < 4; d++) {
                    int ni = i + dr[d];
                    int nj = j + dc[d];

                    if (ni >= 0 && ni < n && nj >= 0 && nj < m &&
                        matrix[ni][nj] < matrix[i][j]) {
                        indegree[i][j]++;
                    }
                }

                if (indegree[i][j] == 0)
                    q.push({i, j});
            }
        }

        int ans = 1;

        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();

            ans = max(ans, dp[r][c]);

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                if (nr < 0 || nr >= n || nc < 0 || nc >= m)
                    continue;

                if (matrix[nr][nc] > matrix[r][c]) {
                    dp[nr][nc] = max(dp[nr][nc], dp[r][c] + 1);

                    indegree[nr][nc]--;

                    if (indegree[nr][nc] == 0)
                        q.push({nr, nc});
                }
            }
        }

        return ans;
    }
};