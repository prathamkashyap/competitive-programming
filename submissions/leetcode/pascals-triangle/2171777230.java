/*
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
*/

import java.util.ArrayList;
import java.util.List;

class Solution {
    public List<List<Integer>> generate(int numRows) {
        List<List<Integer>> ans = new ArrayList<>();

        for (int i = 0; i < numRows; i++) {
            List<Integer> row = new ArrayList<>();

            for (int j = 0; j <= i; j++) {
                if (j == 0 || j == i) {
                    row.add(1);
                } else {
                    row.add(ans.get(i - 1).get(j - 1)
                             + ans.get(i - 1).get(j));
                }
            }

            ans.add(row);
        }

        return ans;
    }
}