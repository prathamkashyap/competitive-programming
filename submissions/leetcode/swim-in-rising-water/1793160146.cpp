class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        vector<vector<bool>> visited(n, vector<bool>(n, false));
        using T = tuple<int, int, int>;
        priority_queue<T, vector<T>, greater<>> pq;
        pq.emplace(grid[0][0], 0, 0);
        visited[0][0] = true;
        int ans = 0;
        int directions[4][2] = {{0,1},{1,0},{0,-1},{-1,0}};
        
        while (!pq.empty()) {
            auto [height, x, y] = pq.top();
            pq.pop();
            ans = max(ans, height);
            if (x == n-1 && y == n-1) return ans;
            for (auto& dir : directions) {
                int nx = x + dir[0];
                int ny = y + dir[1];
                if (nx >= 0 && ny >= 0 && nx < n && ny < n && !visited[nx][ny]) {
                    visited[nx][ny] = true;
                    pq.emplace(grid[nx][ny], nx, ny);
                }
            }
        }
        return ans;
    }
};
