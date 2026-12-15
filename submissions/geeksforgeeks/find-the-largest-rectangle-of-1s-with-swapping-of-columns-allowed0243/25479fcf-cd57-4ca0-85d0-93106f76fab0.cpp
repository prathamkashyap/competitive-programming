class Solution {
public:
    int maxArea(vector<vector<int>>& mat) {
        int n = mat.size();
        int m = mat[0].size();
        int ans = 0;

        vector<int> height(m, 0);

        for (int i = 0; i < n; i++) {
            vector<int> freq(n + 1, 0);

            for (int j = 0; j < m; j++) {
                if (mat[i][j] == 1)
                    height[j]++;
                else
                    height[j] = 0;

                freq[height[j]]++;
            }

            int width = 0;

            for (int h = n; h >= 1; h--) {
                width += freq[h];
                ans = max(ans, h * width);
            }
        }

        return ans;
    }
};