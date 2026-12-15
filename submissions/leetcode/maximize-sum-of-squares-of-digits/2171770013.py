"""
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
"""

class Solution:
    def maxSumOfSquares(self, num: int, sum: int) -> str:
        if sum > 9 * num:
            return ""

        ans = []

        for _ in range(num):
            digit = min(9, sum)

            ans.append(str(digit))
            sum -= digit

        return "".join(ans)