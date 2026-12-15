class Solution {
public:
    vector<vector<int>> searchWord(vector<vector<char>> &mat, string &word) {
        int n = mat.size();
        int m = mat[0].size();
        int len = word.size();

        int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

        vector<vector<int>> ans;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (mat[i][j] != word[0])
                    continue;

                bool found = false;

                for (int d = 0; d < 8 && !found; d++) {
                    int r = i;
                    int c = j;
                    int k = 0;

                    while (k < len &&
                           r >= 0 && r < n &&
                           c >= 0 && c < m &&
                           mat[r][c] == word[k]) {
                        r += dr[d];
                        c += dc[d];
                        k++;
                    }

                    if (k == len)
                        found = true;
                }

                if (found)
                    ans.push_back({i, j});
            }
        }

        return ans;
    }
};