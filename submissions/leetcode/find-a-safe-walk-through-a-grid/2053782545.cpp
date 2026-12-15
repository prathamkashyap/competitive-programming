class Solution {
public:
    bool findSafeWalk(vector<vector<int>>& grid, int health) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> bestHealth(m, vector<int>(n, -1));

        priority_queue<vector<int>> pq;

        int starHealth = health - grid[0][0];

        if (starHealth <= 0)
            return false;
        
        pq.push({starHealth, 0, 0});
        bestHealth[0][0] = starHealth;

        vector<int> dx = {-1, 1, 0, 0};
        vector<int> dy = {0, 0, -1, 1};

        while (!pq.empty()) {
            auto current = pq.top();
            pq.pop();

            int remaining = current[0];
            int x = current[1];
            int y = current[2];

            if (x == m-1 && y == n-1)
                return true;
            
            if (remaining < bestHealth[x][y])
                continue;

            for (int k=0; k<4; k++) {
                int nx = x + dx[k];
                int ny = y + dy[k];

                if (nx < 0 || ny < 0 || nx >= m || ny >= n)
                    continue;
                
                int nextHealth = remaining - grid[nx][ny];

                if (nextHealth <= 0)
                    continue;
                
                if (nextHealth > bestHealth[nx][ny]) {
                    bestHealth[nx][ny] = nextHealth;
                    pq.push({nextHealth, nx, ny});
                }
            }
        }
        return false;
    }
};