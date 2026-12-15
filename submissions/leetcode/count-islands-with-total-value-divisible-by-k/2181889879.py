"""
-------------------------------------------------------
Problem : 3619. Count Islands With Total Value Divisible by K
Approach: Iterative DFS
Pattern : Grid Traversal / Connected Components

Time      : O(m * n)
Aux Space : O(m * n)

Key Insight:
Explore each positive connected component using a stack.
Accumulate its sum, mark visited cells as zero, and
count the island if its sum is divisible by k.
-------------------------------------------------------
"""

from typing import List


class Solution:
    def countIslands(self, grid: List[List[int]], k: int) -> int:
        m, n = len(grid), len(grid[0])
        directions = [(-1, 0), (1, 0), (0, -1), (0, 1)]

        count = 0

        for i in range(m):
            for j in range(n):
                if grid[i][j] == 0:
                    continue

                total = grid[i][j]
                stack = [(i, j)]
                grid[i][j] = 0

                while stack:
                    r, c = stack.pop()

                    for dr, dc in directions:
                        nr = r + dr
                        nc = c + dc

                        if (0 <= nr < m and
                            0 <= nc < n and
                            grid[nr][nc] > 0):

                            total += grid[nr][nc]

                            grid[nr][nc] = 0
                            stack.append((nr, nc))

                if total % k == 0:
                    count += 1

        return count