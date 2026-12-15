/*
-------------------------------------------------------
Problem 1137. N-th Tribonacci Number

Approach : Dynamic Programming
Pattern  : 1D DP, Rolling Variables

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Each Tribonacci number depends only on the previous
three values:

    T(n) = T(n-1) + T(n-2) + T(n-3)

Therefore, we only need to store the last three
values instead of the entire DP array.

-------------------------------------------------------
*/

class Solution {
public:
    int tribonacci(int n) {
        if (n == 0)
            return 0;

        if (n == 1 || n == 2)
            return 1;

        int a = 0;
        int b = 1;
        int c = 1;

        for (int i = 3; i <= n; i++) {
            int next = a + b + c;

            a = b;
            b = c;
            c = next;
        }

        return c;
    }
};