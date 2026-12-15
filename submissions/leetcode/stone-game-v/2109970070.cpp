class Solution {
public:
    int stoneGameV(vector<int>& stoneValue) {
        int n = stoneValue.size();

        vector<long long> prefix(n + 1, 0);

        for (int i = 0; i < n; i++)
            prefix[i + 1] = prefix[i] + stoneValue[i];

        vector<vector<int>> dp(n, vector<int>(n, 0));

        for (int len = 2; len <= n; len++) {
            for (int l = 0; l + len <= n; l++) {
                int r = l + len - 1;

                for (int k = l; k < r; k++) {
                    long long leftSum =
                        prefix[k + 1] - prefix[l];

                    long long rightSum =
                        prefix[r + 1] - prefix[k + 1];

                    if (leftSum < rightSum) {
                        dp[l][r] = max(
                            dp[l][r],
                            (int)leftSum + dp[l][k]
                        );
                    }
                    else if (rightSum < leftSum) {
                        dp[l][r] = max(
                            dp[l][r],
                            (int)rightSum + dp[k + 1][r]
                        );
                    }
                    else {
                        dp[l][r] = max(
                            dp[l][r],
                            (int)leftSum +
                                max(dp[l][k], dp[k + 1][r])
                        );
                    }
                }
            }
        }

        return dp[0][n - 1];
    }
};

/*
-------------------------------------------------------
Problem 1563. Stone Game V

Approach : Interval DP + Prefix Sum
Pattern  : Dynamic Programming, Range Sum, Game Theory

Time      : O(n³)
Aux Space : O(n²)

Key Insight:
dp[l][r] represents the maximum score Alice can obtain
from the interval [l, r]. Try every possible split k.
Using prefix sums gives the left and right sums in O(1),
while dp gives the optimal score from the side Alice keeps.

-------------------------------------------------------
*/