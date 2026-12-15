"""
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

If m = n // 2, the answer is:

    sum(squares[m ... n-1])
    - sum(squares[0 ... m-1])

-------------------------------------------------------
"""

class Solution:
    def maxAlternatingSum(self, nums: list[int]) -> int:
        squares = sorted(num * num for num in nums)

        m = len(nums) // 2

        return sum(squares[m:]) - sum(squares[:m])