/*
-------------------------------------------------------
Problem 2472. Maximum Number of Non-overlapping
Palindrome Substrings

Approach : Dynamic Programming
Pattern  : String DP, Palindrome DP, Interval DP

Time      : O(n^2)
Aux Space : O(n^2)
Output    : O(1)

Key Insight:
First determine whether every substring s[i...j] is a
palindrome.

Then use dp[i] to represent the maximum number of valid
non-overlapping palindromes that can be selected from
the first i characters.

For every palindrome s[j...i-1] with length >= k:
    dp[i] = max(dp[i], dp[j] + 1)

-------------------------------------------------------
*/

class Solution {
public:
    int maxPalindromes(string s, int k) {
        int n = s.size();

        vector<vector<bool>> pal(n, vector<bool>(n, false));

        for (int i = 0; i < n; i++)
            pal[i][i] = true;

        for (int len = 2; len <= n; len++) {
            for (int i = 0; i + len - 1 < n; i++) {
                int j = i + len - 1;

                if (s[i] == s[j] && (len == 2 || pal[i + 1][j - 1]))
                    pal[i][j] = true;
            }
        }

        vector<int> dp(n + 1, 0);

        for (int i = 1; i <= n; i++) {
            dp[i] = dp[i - 1];

            for (int j = 0; j < i; j++) {
                if (i - j >= k && pal[j][i - 1])
                    dp[i] = max(dp[i], dp[j] + 1);
            }
        }

        return dp[n];
    }
};