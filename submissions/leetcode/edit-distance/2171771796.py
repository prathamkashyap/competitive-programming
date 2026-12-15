"""
-------------------------------------------------------
Problem 72. Edit Distance

Approach : Dynamic Programming + Space Optimization
Pattern  : String DP, 1D DP

Time      : O(m * n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
dp[j] represents the minimum operations required to
convert the first i characters of word1 into the first
j characters of word2.

If characters match:
    dp[j] = previous diagonal

Otherwise:
    dp[j] = 1 + min(
        dp[j],     # Delete
        dp[j - 1], # Insert
        prev       # Replace
    )

'prev' stores the previous diagonal value, while
'temp' preserves the old dp[j] before overwriting it.

-------------------------------------------------------
"""

class Solution:
    def minDistance(self, word1: str, word2: str) -> int:
        m = len(word1)
        n = len(word2)

        dp = list(range(n + 1))

        for i in range(1, m + 1):
            prev = dp[0]
            dp[0] = i

            for j in range(1, n + 1):
                temp = dp[j]

                if word1[i - 1] == word2[j - 1]:
                    dp[j] = prev
                else:
                    dp[j] = 1 + min(
                        dp[j],
                        dp[j - 1],
                        prev
                    )

                prev = temp

        return dp[n]