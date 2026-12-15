class Solution {
public:
    bool divisibleByK(vector<int>& arr, int k) {
        vector<bool> dp(k, false);

        for (int x : arr) {
            int rem = x % k;
            vector<bool> next = dp;

            next[rem] = true;

            for (int r = 0; r < k; r++) {
                if (dp[r])
                    next[(r + rem) % k] = true;
            }

            dp = move(next);

            if (dp[0])
                return true;
        }

        return false;
    }
};