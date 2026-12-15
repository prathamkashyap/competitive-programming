class Solution {
public:
    int ans;

    void dfs(vector<vector<int>>& mat, vector<vector<bool>>& visited,
             int r, int c, int xd, int yd, int moves) {

        if (r == xd && c == yd) {
            ans = max(ans, moves);
            return;
        }

        int n = mat.size();
        int m = mat[0].size();

        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        visited[r][c] = true;

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (nr >= 0 && nr < n && nc >= 0 && nc < m &&
                mat[nr][nc] == 1 && !visited[nr][nc]) {

                dfs(mat, visited, nr, nc, xd, yd, moves + 1);
            }
        }

        visited[r][c] = false;
    }

    int longestPath(vector<vector<int>>& mat, int xs, int ys, int xd, int yd) {
        if (mat[xs][ys] == 0 || mat[xd][yd] == 0)
            return -1;

        ans = -1;

        int n = mat.size();
        int m = mat[0].size();

        vector<vector<bool>> visited(n, vector<bool>(m, false));

        dfs(mat, visited, xs, ys, xd, yd, 0);

        return ans;
    }
};