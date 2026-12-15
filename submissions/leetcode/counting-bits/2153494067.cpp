class Solution {
public:
    vector<int> countBits(int n) {
        vector<int> ans(n+1, 0);

        for (int i=1; i<=n; i++) {
            ans[i] = ans[i & (i - 1)] + 1;
        }
        return ans;
    }
};

/*
-------------------------------------------------------
Problem 338. Counting Bits

Approach : Dynamic Programming + Bit Manipulation
Pattern  : 1D DP, Bit Manipulation

Time      : O(n)
Aux Space : O(1)
Output    : O(n)

Key Insight:
For every number i, removing its lowest set bit gives:

    i & (i - 1)

This reduces the number of set bits by exactly one.

Therefore:

    dp[i] = dp[i & (i - 1)] + 1

Since i & (i - 1) < i, the required DP value has
already been calculated.

-------------------------------------------------------
*/