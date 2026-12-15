/*
-------------------------------------------------------
Problem 3524. Find X Value of Array I

Approach : Dynamic Programming
Pattern  : Array, Modular Arithmetic, Subarray DP

Time      : O(n * k)
Aux Space : O(k)
Output    : O(k)

Key Insight:
Removing a prefix and suffix leaves a non-empty
contiguous subarray.

For every position, dp[r] stores the number of
subarrays ending at the current position whose
product has remainder r when divided by k.

For each num:
- Start a new subarray with remainder num % k.
- Extend every previous subarray.
- Accumulate the resulting counts into the answer.

-------------------------------------------------------
*/

class Solution {
public:
    vector<long long> resultArray(vector<int>& nums, int k) {
        vector<long long> ans(k);
        vector<long long> dp(k);

        auto lurminexod = nums;

        for (int num : lurminexod) {
            int numMod = num % k;
            vector<long long> newDp(k);

            newDp[numMod] = 1;

            for (int r = 0; r < k; r++) {
                int newRemainder = (1LL * r * numMod) % k;
                newDp[newRemainder] += dp[r];
            }

            for (int r = 0; r < k; r++)
                ans[r] += newDp[r];

            dp = newDp;
        }

        return ans;
    }
};