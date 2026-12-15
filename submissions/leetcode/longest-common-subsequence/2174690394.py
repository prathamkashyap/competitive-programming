"""
-------------------------------------------------------
Problem 1143. Longest Common Subsequence

Approach : Dynamic Programming
Pattern  : String DP, LCS

Time      : O(m * n)
Aux Space : O(min(m, n))

Key Insight:
If characters match, extend the previous diagonal.
Otherwise, take the maximum of the top and left states.

Use a 1D DP array and preserve the previous diagonal
before overwriting each state.

-------------------------------------------------------
"""

class Solution:
    def longestCommonSubsequence(self, text1: str, text2: str) -> int:
        if len(text2) > len(text1):
            text1, text2 = text2, text1

        m, n = len(text1), len(text2)
        dp = [0] * (n + 1)

        for i in range(1, m + 1):
            prev = 0

            for j in range(1, n + 1):
                temp = dp[j]

                if text1[i - 1] == text2[j - 1]:
                    dp[j] = prev + 1
                else:
                    dp[j] = max(dp[j], dp[j - 1])

                prev = temp

        return dp[n]