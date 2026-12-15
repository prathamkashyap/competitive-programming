"""
-------------------------------------------------------
Problem 200. Number of Islands

Approach : DFS (Iterative)
Pattern  : Graph Traversal, Connected Components

Time      : O(m * n)
Aux Space : O(m * n)

Key Insight:
Every unvisited land cell starts a new island.
Use DFS to visit all connected land cells and mark
them as visited by changing '1' to '0'.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def numIslands(self, grid: List[List[str]]) -> int:
        if not grid or not grid[0]:
            return 0

        m, n = len(grid), len(grid[0])
        islands = 0
        directions = [(-1, 0), (1, 0), (0, -1), (0, 1)]

        for i in range(m):
            for j in range(n):
                if grid[i][j] != '1':
                    continue

                islands += 1
                stack = [(i, j)]
                grid[i][j] = '0'

                while stack:
                    r, c = stack.pop()

                    for dr, dc in directions:
                        nr, nc = r + dr, c + dc

                        if (0 <= nr < m and
                            0 <= nc < n and
                            grid[nr][nc] == '1'):

                            grid[nr][nc] = '0'
                            stack.append((nr, nc))

        return islands