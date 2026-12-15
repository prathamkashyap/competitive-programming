class Solution {
public:
    long long maximumTotalDamage(vector<int>& power) {
        unordered_map<int, int> count;
        for (int damage : power)
            ++count[damage];
        vector<int> uniqueDamages;
        for (auto& [damage, _] : count)
            uniqueDamages.push_back(damage);
        sort(uniqueDamages.begin(), uniqueDamages.end());
        int n = uniqueDamages.size();
        vector<vector<long long>> dp(n, vector<long long>(2));
        for (int i = 0; i < n; ++i) {
            long long damage = uniqueDamages[i];
            if (i == 0) {
                dp[0][0] = 0;
                dp[0][1] = damage * count[damage];
                continue;
            }
            dp[i][0] = max(dp[i-1][0], dp[i-1][1]);
            dp[i][1] = damage * count[damage];
            if (i >= 1 && uniqueDamages[i-1] != damage-1 && uniqueDamages[i-1] != damage-2) {
                dp[i][1] += max(dp[i-1][0], dp[i-1][1]);
            } else if (i >= 2 && uniqueDamages[i-2] != damage-2) {
                dp[i][1] += max(dp[i-2][0], dp[i-2][1]);
            } else if (i >= 3) {
                dp[i][1] += max(dp[i-3][0], dp[i-3][1]);
            }
        }
        return max(dp[n-1][0], dp[n-1][1]);
    }
};
