class Solution {
public:
    vector<vector<double>> memo;

    double dfs(int A, int B) {
        if (A <= 0 && B <= 0) return 0.5;
        if (A <= 0) return 1.0;
        if (B <= 0) return 0.0;
        if (memo[A][B] != -1.0) return memo[A][B];

        memo[A][B] = 0.25 * (
            dfs(max(0, A - 4), B) +
            dfs(max(0, A - 3), max(0, B - 1)) +
            dfs(max(0, A - 2), max(0, B - 2)) +
            dfs(max(0, A - 1), max(0, B - 3))
        );
        return memo[A][B];
    }

    double soupServings(int n) {
        if (n > 4800) return 1.0;
        int N = (n + 24) / 25;
        memo = vector<vector<double>>(N + 1, vector<double>(N + 1, -1.0));
        return dfs(N, N);
    }
};