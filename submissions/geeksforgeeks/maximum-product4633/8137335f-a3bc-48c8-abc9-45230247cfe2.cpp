class Solution {
public:
    int maxProduct(vector<int>& arr, int k) {
        int n = arr.size();

        vector<vector<long long>> dpMax(n + 1, vector<long long>(k + 1, LLONG_MIN));
        vector<vector<long long>> dpMin(n + 1, vector<long long>(k + 1, LLONG_MAX));

        dpMax[0][0] = dpMin[0][0] = 1;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= min(i, k); j++) {
                dpMax[i][j] = dpMax[i - 1][j];
                dpMin[i][j] = dpMin[i - 1][j];

                if (j > 0) {
                    dpMax[i][j] = max({
                        dpMax[i][j],
                        dpMax[i - 1][j - 1] * arr[i - 1],
                        dpMin[i - 1][j - 1] * arr[i - 1]
                    });

                    dpMin[i][j] = min({
                        dpMin[i][j],
                        dpMax[i - 1][j - 1] * arr[i - 1],
                        dpMin[i - 1][j - 1] * arr[i - 1]
                    });
                }
            }
        }

        return (int)dpMax[n][k];
    }
};