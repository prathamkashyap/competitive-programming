"""
-------------------------------------------------------
Problem 118. Pascal's Triangle

Approach : Dynamic Programming
Pattern  : Array, Combinatorics

Time      : O(n^2)
Aux Space : O(1)
Output    : O(n^2)

Key Insight:
Every row starts and ends with 1.

Each interior element is the sum of the two elements
directly above it:

    triangle[i][j] =
        triangle[i-1][j-1] + triangle[i-1][j]

Build each row using the previously generated row.

-------------------------------------------------------
"""

class Solution:
    def generate(self, numRows: int) -> list[list[int]]:
        ans = []

        for i in range(numRows):
            row = [1] * (i + 1)

            for j in range(1, i):
                row[j] = ans[i - 1][j - 1] + ans[i - 1][j]

            ans.append(row)

        return ans