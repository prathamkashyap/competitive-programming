class Solution {
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        int m = (int)heights.size(), n = (int)heights[0].size();
        vector<vector<bool>> pacific(m, vector<bool>(n, false));
        vector<vector<bool>> atlantic(m, vector<bool>(n, false));
        queue<pair<int,int>> pq, aq;
        
        for (int i = 0; i < m; ++i) {
            pq.push({i,0});
            aq.push({i,n-1});
            pacific[i][0] = true;
            atlantic[i][n-1] = true;
        }
        for (int j = 0; j < n; ++j) {
            pq.push({0,j});
            aq.push({m-1,j});
            pacific[0][j] = true;
            atlantic[m-1][j] = true;
        }
        
        bfs(heights, pq, pacific);
        bfs(heights, aq, atlantic);
        
        vector<vector<int>> res;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (pacific[i][j] && atlantic[i][j]) {
                    res.push_back({i,j});
                }
            }
        }
        return res;
    }
    
private:
    void bfs(vector<vector<int>>& heights, queue<pair<int,int>>& q, vector<vector<bool>>& visited) {
        int m = (int)heights.size(), n = (int)heights[0].size();
        vector<int> directions = {0, 1, 0, -1, 0};
        
        while (!q.empty()) {
            auto [x,y] = q.front(); q.pop();
            for (int d = 0; d < 4; ++d) {
                int nx = x + directions[d];
                int ny = y + directions[d+1];
                if (nx >= 0 && ny >= 0 && nx < m && ny < n &&
                    !visited[nx][ny] && heights[nx][ny] >= heights[x][y]) {
                    visited[nx][ny] = true;
                    q.push({nx, ny});
                }
            }
        }
    }
};
