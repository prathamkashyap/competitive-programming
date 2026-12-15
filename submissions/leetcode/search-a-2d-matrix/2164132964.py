"""
-------------------------------------------------------
Problem 74. Search a 2D Matrix

Approach : Binary Search
Pattern  : Binary Search, Matrix

Time      : O(log(m * n))
Aux Space : O(1)
Output    : O(1)

Key Insight:
Treat the matrix as one sorted 1D array of length
m * n.

For a virtual index mid:

    row = mid // n
    col = mid % n

Perform standard binary search on this virtual array.

-------------------------------------------------------
"""

class Solution:
    def searchMatrix(self, matrix: list[list[int]], target: int) -> bool:
        m = len(matrix)
        n = len(matrix[0])

        left = 0
        right = m * n - 1

        while left <= right:
            mid = left + (right - left) // 2

            row = mid // n
            col = mid % n

            if matrix[row][col] == target:
                return True
            elif matrix[row][col] < target:
                left = mid + 1
            else:
                right = mid - 1

        return False