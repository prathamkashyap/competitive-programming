class Solution {
public:
    int shortestPath(vector<vector<int>> &mat) {
        int n = mat.size();
        int m = mat[0].size();

        vector<vector<int>> unsafe(n, vector<int>(m, 0));
        queue<pair<int, int>> q;

        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (mat[i][j] == 0) {
                    unsafe[i][j] = 1;

                    for (int d = 0; d < 4; d++) {
                        int ni = i + dr[d];
                        int nj = j + dc[d];

                        if (ni >= 0 && ni < n && nj >= 0 && nj < m)
                            unsafe[ni][nj] = 1;
                    }
                }
            }
        }

        vector<vector<int>> dist(n, vector<int>(m, -1));

        for (int i = 0; i < n; i++) {
            if (!unsafe[i][0]) {
                dist[i][0] = 1;
                q.push({i, 0});
            }
        }

        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();

            if (c == m - 1)
                return dist[r][c];

            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                if (nr >= 0 && nr < n && nc >= 0 && nc < m &&
                    !unsafe[nr][nc] && dist[nr][nc] == -1) {
                    dist[nr][nc] = dist[r][c] + 1;
                    q.push({nr, nc});
                }
            }
        }

        return -1;
    }
};