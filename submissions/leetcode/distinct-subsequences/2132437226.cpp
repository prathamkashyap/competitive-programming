class Solution {
public:
    int numDistinct(string s, string t) {
        int n = t.size();

        vector<unsigned long long> dp(n+1, 0);
        dp[0] = 1;

        for (char c : s) {
            for (int j=n; j>=1; j--) {
                if (c == t[j-1]) {
                    dp[j] += dp[j-1];
                }
            }
        }
        return dp[n];
    }
};

/*
-------------------------------------------------------
Problem 115. Distinct Subsequences

Approach : Dynamic Programming
Pattern  : String / DP / Subsequences

Time      : O(m * n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
For every character in s, either skip it or use it to
match the current character of t.

If s[i] == t[j-1]:

    dp[j] += dp[j-1]

Traverse t backward so that dp[j-1] belongs to the
previous iteration and is not overwritten prematurely.

dp[0] = 1 because the empty string has exactly one
subsequence: selecting nothing.

-------------------------------------------------------
*/