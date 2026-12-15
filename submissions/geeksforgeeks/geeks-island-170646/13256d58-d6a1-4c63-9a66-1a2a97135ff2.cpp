class Solution {
public:
    int countCoordinates(vector<vector<int>>& mat) {
        int n = mat.size();
        int m = mat[0].size();

        vector<vector<bool>> p(n, vector<bool>(m, false));
        vector<vector<bool>> q(n, vector<bool>(m, false));

        queue<pair<int, int>> qp, qq;

        for (int i = 0; i < n; i++) {
            qp.push({i, 0});
            p[i][0] = true;

            qq.push({i, m - 1});
            q[i][m - 1] = true;
        }

        for (int j = 0; j < m; j++) {
            if (!p[0][j]) {
                qp.push({0, j});
                p[0][j] = true;
            }

            if (!q[n - 1][j]) {
                qq.push({n - 1, j});
                q[n - 1][j] = true;
            }
        }

        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        auto bfs = [&](queue<pair<int, int>>& qu,
                       vector<vector<bool>>& visited) {
            while (!qu.empty()) {
                auto [r, c] = qu.front();
                qu.pop();

                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];

                    if (nr < 0 || nr >= n || nc < 0 || nc >= m)
                        continue;

                    if (visited[nr][nc])
                        continue;

                    if (mat[nr][nc] >= mat[r][c]) {
                        visited[nr][nc] = true;
                        qu.push({nr, nc});
                    }
                }
            }
        };

        bfs(qp, p);
        bfs(qq, q);

        int ans = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (p[i][j] && q[i][j])
                    ans++;
            }
        }

        return ans;
    }
};