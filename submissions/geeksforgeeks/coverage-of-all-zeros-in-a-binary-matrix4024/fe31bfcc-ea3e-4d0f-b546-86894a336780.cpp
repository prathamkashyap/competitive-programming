class Solution {
public:
    int findCoverage(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int m = matrix[0].size();
        int ans = 0;

        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (matrix[i][j] != 0)
                    continue;

                for (int d = 0; d < 4; d++) {
                    int r = i + dr[d];
                    int c = j + dc[d];

                    while (r >= 0 && r < n && c >= 0 && c < m) {
                        if (matrix[r][c] == 1) {
                            ans++;
                            break;
                        }

                        r += dr[d];
                        c += dc[d];
                    }
                }
            }
        }

        return ans;
    }
};