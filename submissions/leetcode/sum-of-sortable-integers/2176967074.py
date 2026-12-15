"""
-------------------------------------------------------
Problem 3886. Sum of Sortable Integers

Approach : Divisor Enumeration + Prefix/Suffix Arrays
Pattern  : Arrays, Sorting, Mathematical Enumeration

Time      : O(n + sigma(n))
Aux Space : O(n)

Key Insight:
A block can be sorted by cyclic rotation if its
circular sequence has at most one strict descent.

Also, every element before a block must be <= every
element from that block onward.

sigma(n) = sum of all positive divisors of n.

-------------------------------------------------------
"""

from typing import List


class Solution:
    def sortableIntegers(self, nums: List[int]) -> int:
        n = len(nums)

        pref_max = [0] * (n + 1)
        for i, x in enumerate(nums):
            pref_max[i + 1] = max(pref_max[i], x)

        suff_min = [10**9] * (n + 1)
        for i in range(n - 1, -1, -1):
            suff_min[i] = min(nums[i], suff_min[i + 1])

        pref_drop = [0] * n
        for i in range(1, n):
            pref_drop[i] = (
                pref_drop[i - 1] + (nums[i - 1] > nums[i])
            )

        def check(k: int) -> bool:
            for start in range(0, n, k):
                end = start + k - 1

                drops = pref_drop[end] - pref_drop[start]

                # Include the circular boundary.
                if nums[end] > nums[start]:
                    drops += 1

                if drops > 1 or pref_max[start] > suff_min[start]:
                    return False

            return True

        ans = 0

        d = 1
        while d <= n // d:
            if n % d == 0:
                if check(d):
                    ans += d

                other = n // d

                if other != d and check(other):
                    ans += other

            d += 1

        return ans