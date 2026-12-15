/*

-------------------------------------------------------
Problem 54. Spiral Matrix

Approach : Simulation
Pattern  : Matrix Traversal

Time      : O(m × n)
Aux Space : O(1)
Output    : O(m × n)

Key Insight:
Maintain four boundaries (top, bottom, left, right)
representing the current unvisited rectangle. Traverse
the matrix layer by layer in four directions (right,
down, left, up), shrinking the corresponding boundary
after each traversal until all elements are visited.

-------------------------------------------------------

*/
class Solution {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();

        int top = 0, bottom = m - 1;
        int left = 0, right = n - 1;

        vector<int> ans;

        while (top <= bottom && left <= right) {
            for (int i = left; i <= right; i++)
                ans.push_back(matrix[top][i]);

            top++;

            for (int i = top; i <= bottom; i++)
                ans.push_back(matrix[i][right]);

            right--;

            if (top <= bottom) {
                for (int i = right; i >= left; i--)
                    ans.push_back(matrix[bottom][i]);

                bottom--;
            }

            if (left <= right) {
                for (int i = bottom; i >= top; i--)
                    ans.push_back(matrix[i][left]);

                left++;
            }
        }

        return ans;
    }
};