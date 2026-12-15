/*

-------------------------------------------------------
Problem 48. Rotate Image

Approach : Transpose + Reverse
Pattern  : Matrix

Time      : O(n²)
Aux Space : O(1)
Output    : O(1)

Key Insight:
A 90° clockwise rotation can be achieved in two in-place
operations:
1. Transpose the matrix (swap rows and columns).
2. Reverse every row.
Together, these transformations produce the desired
rotation without using an additional matrix.

-------------------------------------------------------

*/

class Solution {
public:
    void rotate(vector<vector<int>>& matrix) {
        int n = matrix.size();

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                swap(matrix[i][j], matrix[j][i]);
            }
        }

        for (int i = 0; i < n; i++) {
            reverse(matrix[i].begin(), matrix[i].end());
        }
    }
};