"""
-------------------------------------------------------
Problem 55. Jump Game

Approach : Greedy
Pattern  : Arrays, Reachability

Time      : O(n)
Aux Space : O(1)

Key Insight:
Track the farthest reachable index.

If i > farthest, the current index is unreachable.
Otherwise, extend reach using i + nums[i].

-------------------------------------------------------
"""

from typing import List

class Solution:
    def canJump(self, nums: List[int]) -> bool:
        farthest = 0
        n = len(nums)

        for i in range(n):
            if i > farthest:
                return False

            farthest = max(farthest, i + nums[i])

            if farthest >= n - 1:
                return True

        return True