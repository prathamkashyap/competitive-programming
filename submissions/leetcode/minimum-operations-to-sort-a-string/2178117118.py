"""
-------------------------------------------------------
Problem 3863. Minimum Operations to Sort a String

Approach : Greedy + Case Analysis
Pattern  : Strings

Time      : O(n)
Aux Space : O(1)

Key Insight:
The answer depends on the positions of the minimum
and maximum characters.

Already sorted -> 0
Unsorted length 2 -> -1
Minimum at start or maximum at end -> 1
Minimum or maximum in the interior -> 2
Otherwise -> 3

-------------------------------------------------------
"""

class Solution:
    def minOperations(self, s: str) -> int:
        n = len(s)

        if all(s[i - 1] <= s[i] for i in range(1, n)):
            return 0

        if n == 2:
            return -1

        mn = min(s)
        mx = max(s)

        if s[0] == mn or s[-1] == mx:
            return 1

        for i in range(1, n - 1):
            if s[i] == mn or s[i] == mx:
                return 2

        return 3