"""
-------------------------------------------------------
Problem 3551. Minimum Swaps to Sort by Digit Sum

Approach : Sorting + Cycle Detection
Pattern  : Arrays, Hashing, Permutations

Time      : O(n log n) expected
Aux Space : O(n)

Key Insight:
Sort elements by (digit sum, value).

Map each value to its target sorted index.
Each permutation cycle of length k requires k - 1 swaps.

-------------------------------------------------------
"""

from typing import List


class Solution:
    def minSwaps(self, nums: List[int]) -> int:
        def digit_sum(x: int) -> int:
            total = 0

            while x > 0:
                total += x % 10
                x //= 10

            return total

        n = len(nums)

        ordered = sorted(nums, key=lambda x: (digit_sum(x), x))

        target_index = {
            value: i for i, value in enumerate(ordered)
        }

        visited = [False] * n
        swaps = 0

        for i in range(n):
            if visited[i]:
                continue

            j = i
            cycle_size = 0

            while not visited[j]:
                visited[j] = True
                j = target_index[nums[j]]
                cycle_size += 1

            swaps += cycle_size - 1

        return swaps