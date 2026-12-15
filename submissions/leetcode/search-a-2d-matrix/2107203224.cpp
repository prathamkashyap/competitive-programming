class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = matrix.size();
        int n = matrix[0].size();

        int low = 0;
        int high = m * n - 1;

        while (low <= high) {
            int mid = high - (high-low) / 2;

            int row = mid / n;
            int col = mid % n;

            if (matrix[row][col] == target)
                return true;

            if (matrix[row][col] < target)
                low = mid + 1;
            else
                high = mid - 1;
        }
        return false;
    }
};

/*
-------------------------------------------------------
Problem 74. Search a 2D Matrix

Approach : Binary Search
Pattern  : Binary Search, Matrix

Time      : O(log(m × n))
Aux Space : O(1)

Key Insight:
Because every row is sorted and each row starts after
the previous row ends, the matrix can be viewed as one
sorted array. Convert a 1D index into a matrix position
using row = index / n and col = index % n.

-------------------------------------------------------
*/