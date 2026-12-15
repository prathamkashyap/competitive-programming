"""
-------------------------------------------------------
Problem : 3882. Minimum XOR Path in a Grid
Approach: Dynamic Programming + Bit Manipulation
Pattern : Grid DP / Reachable States

Time      : O(m * n * 1024)
Aux Space : O(n * 1024)

Key Insight:
Track every reachable XOR value at each cell.
A larger intermediate XOR can produce a smaller final
XOR, so storing only the minimum is insufficient.
-------------------------------------------------------
"""

from typing import List


class Solution:
    def minCost(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])
        LIMIT = 1024

        dp = [[False] * LIMIT for _ in range(n)]

        for i in range(m):
            for j in range(n):
                val = grid[i][j]
                cur = [False] * LIMIT

                if i == 0 and j == 0:
                    cur[val] = True
                else:
                    above = dp[j] if i > 0 else None
                    left = dp[j - 1] if j > 0 else None

                    for x in range(LIMIT):
                        if above is not None and above[x]:
                            cur[x ^ val] = True

                        if left is not None and left[x]:
                            cur[x ^ val] = True

                dp[j] = cur

        for x in range(LIMIT):
            if dp[n - 1][x]:
                return x

        return -1