class Solution {
public:
    int minStepToReachTarget(vector<int>& KnightPos, vector<int>& TargetPos, int N) {
        int sr = KnightPos[0] - 1;
        int sc = KnightPos[1] - 1;
        int tr = TargetPos[0] - 1;
        int tc = TargetPos[1] - 1;

        if (sr == tr && sc == tc)
            return 0;

        int dr[] = {-2, -2, -1, -1, 1, 1, 2, 2};
        int dc[] = {-1, 1, -2, 2, -2, 2, -1, 1};

        vector<vector<int>> dist(N, vector<int>(N, -1));
        queue<pair<int, int>> q;

        dist[sr][sc] = 0;
        q.push({sr, sc});

        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();

            for (int i = 0; i < 8; i++) {
                int nr = r + dr[i];
                int nc = c + dc[i];

                if (nr >= 0 && nr < N && nc >= 0 && nc < N &&
                    dist[nr][nc] == -1) {
                    dist[nr][nc] = dist[r][c] + 1;

                    if (nr == tr && nc == tc)
                        return dist[nr][nc];

                    q.push({nr, nc});
                }
            }
        }

        return -1;
    }
};