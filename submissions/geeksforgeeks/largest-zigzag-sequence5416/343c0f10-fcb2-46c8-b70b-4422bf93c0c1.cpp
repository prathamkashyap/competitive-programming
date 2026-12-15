class Solution {
public:
    int zigzagSequence(vector<vector<int>>& mat) {
        int n = mat.size();

        vector<int> dp = mat[0];

        for (int i = 1; i < n; i++) {
            vector<int> cur(n);

            for (int j = 0; j < n; j++) {
                int best = 0;

                for (int k = 0; k < n; k++) {
                    if (k != j)
                        best = max(best, dp[k]);
                }

                cur[j] = mat[i][j] + best;
            }

            dp = cur;
        }

        return *max_element(dp.begin(), dp.end());
    }
};