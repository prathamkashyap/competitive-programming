"""
-------------------------------------------------------
Problem 763. Partition Labels

Approach : Greedy
Pattern  : Strings, Last Occurrence

Time      : O(n)
Aux Space : O(1)

Key Insight:
Track the last occurrence of every character.

Extend the current partition's end to include the
last occurrence of every character encountered.

When i == end, finalize the partition.

-------------------------------------------------------
"""

from typing import List

class Solution:
    def partitionLabels(self, s: str) -> List[int]:
        last = [0] * 26

        for i, ch in enumerate(s):
            last[ord(ch) - ord('a')] = i

        ans = []
        start = 0
        end = 0

        for i, ch in enumerate(s):
            end = max(end, last[ord(ch) - ord('a')])

            if i == end:
                ans.append(end - start + 1)
                start = i + 1

        return ans