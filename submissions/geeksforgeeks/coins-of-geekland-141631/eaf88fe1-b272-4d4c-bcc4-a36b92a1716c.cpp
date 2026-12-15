class Solution {
public:
    int maximumSum(vector<vector<int>>& mat, int k) {
        int n = mat.size();

        vector<vector<long long>> prefix(n + 1, vector<long long>(n + 1, 0));

        // Build 2D prefix sum
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                prefix[i + 1][j + 1] =
                    mat[i][j]
                    + prefix[i][j + 1]
                    + prefix[i + 1][j]
                    - prefix[i][j];
            }
        }

        long long ans = LLONG_MIN;

        // Try every k x k sub-matrix
        for (int i = 0; i + k <= n; i++) {
            for (int j = 0; j + k <= n; j++) {
                long long sum =
                    prefix[i + k][j + k]
                    - prefix[i][j + k]
                    - prefix[i + k][j]
                    + prefix[i][j];

                ans = max(ans, sum);
            }
        }

        return (int)ans;
    }
};