/*
-------------------------------------------------------
Problem 97. Interleaving String

Approach : Dynamic Programming (Space Optimized)
Pattern  : 2D DP, String Matching

Time      : O(m * n)
Aux Space : O(n)

Key Insight:
dp[j] represents whether the first `i` characters of s1
and the first `j` characters of s2 can form the first
`i + j` characters of s3.

At every position, we have two choices:

1. Take the next character from s1:
       s1[i - 1] == s3[i + j - 1]

2. Take the next character from s2:
       s2[j - 1] == s3[i + j - 1]

Therefore:

    dp[j] = (dp[j] && s1[i - 1] == s3[i + j - 1])
         || (dp[j - 1] && s2[j - 1] == s3[i + j - 1])

Only the previous/current row is required, so the
2D DP table is compressed into one dimension.

-------------------------------------------------------
*/

class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int m = s1.size();
        int n = s2.size();

        if (m + n != s3.size())
            return false;

        vector<bool> dp(n + 1, false);

        dp[0] = true;

        // Using only s2
        for (int j = 1; j <= n; j++) {
            dp[j] = dp[j - 1] && s2[j - 1] == s3[j - 1];
        }

        for (int i = 1; i <= m; i++) {
            // Using only s1
            dp[0] = dp[0] && s1[i - 1] == s3[i - 1];

            for (int j = 1; j <= n; j++) {
                char current = s3[i + j - 1];

                bool fromS1 =
                    dp[j] && s1[i - 1] == current;

                bool fromS2 =
                    dp[j - 1] && s2[j - 1] == current;

                dp[j] = fromS1 || fromS2;
            }
        }

        return dp[n];
    }
};