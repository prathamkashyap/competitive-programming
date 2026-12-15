"""
-------------------------------------------------------
Problem 49. Group Anagrams

Approach : Hash Map + Sorting
Pattern  : Strings, Hashing

Time      : O(n * k log k)
Aux Space : O(n * k)

Key Insight:
Anagrams have the same sorted representation.
Use the sorted string as the hash map key and group
all strings that share that key.

n = number of strings
k = maximum string length

-------------------------------------------------------
"""

from typing import List
from collections import defaultdict

class Solution:
    def groupAnagrams(self, strs: List[str]) -> List[List[str]]:
        groups = defaultdict(list)

        for s in strs:
            key = ''.join(sorted(s))
            groups[key].append(s)

        return list(groups.values())