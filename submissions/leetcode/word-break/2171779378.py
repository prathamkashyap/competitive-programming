"""
-------------------------------------------------------
Problem 139. Word Break

Approach : Dynamic Programming + Hash Set
Pattern  : String, DP

Time      : O(n * L^2)
Aux Space : O(n + D)

Key Insight:
dp[i] indicates whether s[0...i-1] can be segmented.

If dp[j] is true and s[j:i] exists in the dictionary,
dp[i] becomes true.

L = maximum dictionary word length
D = total characters in the dictionary

-------------------------------------------------------
"""

from typing import List

class Solution:
    def wordBreak(self, s: str, wordDict: List[str]) -> bool:
        words = set(wordDict)
        n = len(s)
        max_len = max(map(len, wordDict))

        dp = [False] * (n + 1)
        dp[0] = True

        for i in range(1, n + 1):
            for j in range(max(0, i - max_len), i):
                if dp[j] and s[j:i] in words:
                    dp[i] = True
                    break

        return dp[n]