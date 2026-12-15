class Solution {
public:
    int distinctSubseqII(string s) {
        const long long MOD = 1e9 + 7;

        vector<long long> dp(26, 0);
        long long total = 0;

        for (char c : s) {
            int index = c - 'a';

            long long add = (total + 1) % MOD;

            total = (total - dp[index] + add + MOD) % MOD;
            dp[index] = add;
        }

        return total;
    }
};

/*
-------------------------------------------------------
Problem 940. Distinct Subsequences II

Approach : Dynamic Programming
Pattern  : String / DP / Last Occurrence

Time      : O(n)
Aux Space : O(26)
Output    : O(1)

Key Insight:
dp[c] stores the number of distinct subsequences ending
with character c.

For every new character c, all existing subsequences
can append c, and the empty subsequence can produce c.

Thus:

    dp[c] = total + 1

Replacing the previous dp[c] removes duplicates that
would otherwise be counted again.

-------------------------------------------------------
*/