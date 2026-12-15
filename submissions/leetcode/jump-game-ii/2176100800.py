"""
-------------------------------------------------------
Problem 45. Jump Game II

Approach : Greedy
Pattern  : Arrays, Reachability

Time      : O(n)
Aux Space : O(1)

Key Insight:
Track the farthest reachable index.

When i reaches currentEnd, use one more jump
and extend the current range to farthest.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def jump(self, nums: List[int]) -> int:
        jumps = 0
        current_end = 0
        farthest = 0
        n = len(nums)

        for i in range(n - 1):
            farthest = max(farthest, i + nums[i])

            if i == current_end:
                jumps += 1
                current_end = farthest

        return jumps