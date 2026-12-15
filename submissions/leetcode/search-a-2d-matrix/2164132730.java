/*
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

    row = mid / n
    col = mid % n

Perform standard binary search on this virtual array.

-------------------------------------------------------
*/

class Solution {
    public boolean searchMatrix(int[][] matrix, int target) {
        int m = matrix.length;
        int n = matrix[0].length;

        int left = 0;
        int right = m * n - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            int row = mid / n;
            int col = mid % n;

            if (matrix[row][col] == target)
                return true;
            else if (matrix[row][col] < target)
                left = mid + 1;
            else
                right = mid - 1;
        }

        return false;
    }
}