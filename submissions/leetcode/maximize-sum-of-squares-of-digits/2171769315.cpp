/*
-------------------------------------------------------
Problem 3723. Maximize Sum of Squares of Digits

Approach : Greedy + Math
Pattern  : Greedy, String Construction

Time      : O(num)
Aux Space : O(1)
Output    : O(num)

Key Insight:
Place as many 9s as possible from left to right,
followed by the remaining digit and then zeros.

This maximizes the sum of squared digits. Placing
larger digits first also maximizes the number when
multiple numbers achieve the same score.

If sum > 9 * num, return an empty string.

-------------------------------------------------------
*/

class Solution {
public:
    string maxSumOfSquares(int num, int sum) {
        if (sum > 9 * num)
            return "";

        string ans;

        for (int i = 0; i < num; i++) {
            int digit = min(9, sum);

            ans += char('0' + digit);
            sum -= digit;
        }

        return ans;
    }
};