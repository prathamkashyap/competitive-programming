"""
-------------------------------------------------------
Problem : 3963. Create Grid With Exactly One Path
Approach: Greedy Construction
Pattern : Grid Construction

Time      : O(m * n)
Aux Space : O(m * n), including the output grid

Key Insight:
Open the first row and the last column.
Every other cell remains blocked, forcing a unique
path: right across the first row, then down.
-------------------------------------------------------
"""


class Solution:
    def createGrid(self, m: int, n: int) -> list[str]:
        grid = [['#'] * n for _ in range(m)]

        grid[0] = ['.'] * n

        for i in range(m):
            grid[i][n - 1] = '.'

        return [''.join(row) for row in grid]