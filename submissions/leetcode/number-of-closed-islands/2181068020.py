"""
-------------------------------------------------------
Problem : 1254. Number of Closed Islands
Approach: DFS / Flood Fill
Pattern : Grid Traversal / Connected Components

Time      : O(m * n)
Aux Space : O(m * n)

Key Insight:
An island is closed if none of its land cells touches
the grid boundary. DFS explores and marks the entire
island while checking whether it is closed.
-------------------------------------------------------
"""

from typing import List


class Solution:
    def closedIsland(self, grid: List[List[int]]) -> int:
        m, n = len(grid), len(grid[0])

        def dfs(r: int, c: int) -> bool:
            if r < 0 or r >= m or c < 0 or c >= n:
                return False

            if grid[r][c] == 1:
                return True

            grid[r][c] = 1  # Mark as visited.

            closed = True

            if not dfs(r - 1, c):
                closed = False
            if not dfs(r + 1, c):
                closed = False
            if not dfs(r, c - 1):
                closed = False
            if not dfs(r, c + 1):
                closed = False

            return closed

        count = 0

        for i in range(m):
            for j in range(n):
                if grid[i][j] == 0 and dfs(i, j):
                    count += 1

        return count