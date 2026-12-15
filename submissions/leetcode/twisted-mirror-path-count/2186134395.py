"""
-------------------------------------------------------
Problem : 3665. Twisted Mirror Path Count
Approach: Dynamic Programming + Space Optimization
Pattern : Grid DP / State Transition

Time      : O(m * n)
Aux Space : O(n)

Key Insight:
down[j] stores paths arriving from above.
right stores paths arriving from the left.

Empty cell: Both directions receive the sum.
Mirror    : Swap the two incoming path counts.

Invalid boundary reflections are naturally discarded.
-------------------------------------------------------
"""

from typing import List


class Solution:
    def uniquePaths(self, grid: List[List[int]]) -> int:
        MOD = 10**9 + 7

        m, n = len(grid), len(grid[0])

        down = [0] * n
        down[0] = 1

        for i in range(m):
            right = 0

            for j in range(n):
                if grid[i][j] == 1:
                    right, down[j] = down[j], right
                else:
                    ways = (right + down[j]) % MOD

                    right = ways
                    down[j] = ways

        return down[n - 1]