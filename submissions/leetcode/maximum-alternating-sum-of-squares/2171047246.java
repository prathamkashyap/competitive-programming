/*
-------------------------------------------------------
Problem 3727. Maximum Alternating Sum of Squares

Approach : Greedy + Sorting
Pattern  : Array, Greedy, Sorting

Time      : O(n log n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Square every element and sort the squared values.

Larger squared values should occupy positive positions,
while smaller squared values occupy negative positions.

If m = n / 2, the answer is:

    sum(squares[m ... n-1])
    - sum(squares[0 ... m-1])

Use long to avoid overflow in the total sum.

-------------------------------------------------------
*/

import java.util.Arrays;

class Solution {
    public long maxAlternatingSum(int[] nums) {
        int n = nums.length;
        long[] squares = new long[n];

        for (int i = 0; i < n; i++)
            squares[i] = 1L * nums[i] * nums[i];

        Arrays.sort(squares);

        int m = n / 2;
        long ans = 0;

        for (int i = 0; i < m; i++)
            ans -= squares[i];

        for (int i = m; i < n; i++)
            ans += squares[i];

        return ans;
    }
}