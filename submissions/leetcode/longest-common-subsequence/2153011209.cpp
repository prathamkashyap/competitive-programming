/*
-------------------------------------------------------
Problem 1143. Longest Common Subsequence

Approach : Dynamic Programming
Pattern  : 2D DP, String DP, LCS

Time      : O(m * n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Let dp[j] represent the LCS length between the
processed prefix of text1 and the first j characters
of text2.

If characters match:
    dp[j] = previous diagonal + 1

Otherwise:
    dp[j] = max(current left, previous upper)

The previous diagonal value is stored separately
before overwriting dp[j].

-------------------------------------------------------
*/

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.size();
        int n = text2.size();

        vector<int> dp(n + 1, 0);

        for (int i = 1; i <= m; i++) {
            int diagonal = 0;

            for (int j = 1; j <= n; j++) {
                int upper = dp[j];

                if (text1[i - 1] == text2[j - 1]) {
                    dp[j] = diagonal + 1;
                }
                else {
                    dp[j] = max(dp[j], dp[j - 1]);
                }

                diagonal = upper;
            }
        }

        return dp[n];
    }
};