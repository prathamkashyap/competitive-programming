/*
-------------------------------------------------------
Problem 118. Pascal's Triangle

Approach : Dynamic Programming
Pattern  : Array, Combinatorics

Time      : O(n^2)
Aux Space : O(1)
Output    : O(n^2)

Key Insight:
Every row starts and ends with 1. Each interior element
is the sum of the two elements directly above it:

    triangle[i][j] =
        triangle[i-1][j-1] + triangle[i-1][j]

Build each row using the previously generated row.

-------------------------------------------------------
*/

class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> ans;

        for (int i = 0; i < numRows; i++) {
            vector<int> row(i + 1, 1);

            for (int j = 1; j < i; j++) {
                row[j] = ans[i - 1][j - 1] + ans[i - 1][j];
            }

            ans.push_back(row);
        }

        return ans;
    }
};