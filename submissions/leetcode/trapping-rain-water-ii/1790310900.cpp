class Solution {
public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        int m = (int)heightMap.size();
        if (m == 0) return 0;
        int n = (int)heightMap[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        auto cmp = [&](const array<int,3>& a, const array<int,3>& b) { return a[0] > b[0]; };
        priority_queue<array<int,3>, vector<array<int,3>>, decltype(cmp)> pq(cmp);

        for (int i = 0; i < m; ++i) {
            pq.push({heightMap[i][0], i, 0});
            pq.push({heightMap[i][n-1], i, n-1});
            visited[i][0] = visited[i][n-1] = true;
        }
        for (int j = 1; j < n - 1; ++j) {
            pq.push({heightMap[0][j], 0, j});
            pq.push({heightMap[m-1][j], m-1, j});
            visited[0][j] = visited[m-1][j] = true;
        }

        int res = 0;
        vector<int> dirs = {-1, 0, 1, 0, -1};
        while (!pq.empty()) {
            auto cur = pq.top();
            pq.pop();
            int h = cur[0], x = cur[1], y = cur[2];
            for (int d = 0; d < 4; ++d) {
                int nx = x + dirs[d], ny = y + dirs[d+1];
                if (nx < 0 || ny < 0 || nx >= m || ny >= n || visited[nx][ny])
                    continue;
                visited[nx][ny] = true;
                if (heightMap[nx][ny] < h)
                    res += h - heightMap[nx][ny];
                pq.push({max(h, heightMap[nx][ny]), nx, ny});
            }
        }
        return res;
    }
};