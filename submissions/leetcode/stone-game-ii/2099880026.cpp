class Solution {
public:
    vector<int> suffix;
    vector<vector<int>> dp;

    int solve(int i, int m) {
        int n = suffix.size() - 1;

        if (i >= n)
            return 0;

        if (dp[i][m] != -1)
            return dp[i][m];

        int total = suffix[i];
        int best = 0;

        for (int x = 1; x <= 2 * m && i + x <= n; x++) {
            int nextM = max(m, x);

            int opponent = solve(i + x, nextM);
            best = max(best, total - opponent);
        }

        return dp[i][m] = best;
    }

    int stoneGameII(vector<int>& piles) {
        int n = piles.size();

        suffix.resize(n + 1, 0);

        for (int i = n - 1; i >= 0; i--)
            suffix[i] = suffix[i + 1] + piles[i];

        dp.assign(n, vector<int>(n + 1, -1));

        return solve(0, 1);
    }
};

/*

-------------------------------------------------------
Problem 1140. Stone Game II

Approach : Dynamic Programming + Minimax
Pattern  : Game Theory, DP, Suffix Sum

Time      : O(n^3)
Aux Space : O(n^2)
Output    : O(1)

Key Insight:
dp[i][M] represents the maximum stones the current
player can obtain from position i when the current
maximum take value is M. If the player takes X stones,
the opponent receives the optimal result from state
(i + X, max(M, X)). Therefore, maximize the stones
obtained by subtracting the opponent's optimal result
from the total stones remaining.

-------------------------------------------------------

*/