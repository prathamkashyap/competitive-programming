"""
-------------------------------------------------------
Problem 1569. Number of Ways to Reorder Array to Get Same BST

Approach : Combinatorics + Divide and Conquer
Pattern  : BST, Recursion, Pascal's Triangle

Time      : O(n^2)
Aux Space : O(n^2)

Key Insight:
Partition elements by value relative to the root.
Interleave the left and right subtree sequences in
C(n - 1, leftSize) ways.

Subtract 1 to exclude the original ordering.

-------------------------------------------------------
"""

import sys
from typing import List

sys.setrecursionlimit(10000)

MOD = 10**9 + 7


class Solution:
    def numOfWays(self, nums: List[int]) -> int:
        n = len(nums)

        choose = [[0] * (n + 1) for _ in range(n + 1)]

        for i in range(n + 1):
            choose[i][0] = choose[i][i] = 1

            for j in range(1, i):
                choose[i][j] = (
                    choose[i - 1][j - 1] + choose[i - 1][j]
                ) % MOD

        def dfs(arr: List[int]) -> int:
            size = len(arr)

            if size <= 2:
                return 1

            root = arr[0]
            left = [x for x in arr[1:] if x < root]
            right = [x for x in arr[1:] if x > root]

            ways = choose[size - 1][len(left)]
            ways = ways * dfs(left) % MOD
            ways = ways * dfs(right) % MOD

            return ways

        return (dfs(nums) - 1) % MOD