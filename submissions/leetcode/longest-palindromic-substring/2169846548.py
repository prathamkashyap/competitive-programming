"""
-------------------------------------------------------
Problem 5. Longest Palindromic Substring

Approach : Expand Around Center
Pattern  : Two Pointers, Palindrome Expansion

Time      : O(n^2)
Aux Space : O(1)
Output    : O(n)

Key Insight:
Every palindrome has a center.

For each index i, consider two cases:
1. Odd-length palindrome  -> expand from (i, i)
2. Even-length palindrome -> expand from (i, i + 1)

Expand while the characters on both sides match.
Keep track of the longest palindrome found.

-------------------------------------------------------
"""

class Solution:
    def longestPalindrome(self, s: str) -> str:
        n = len(s)

        if n < 2:
            return s

        start = 0
        max_length = 1

        def expand(left: int, right: int) -> int:
            while (
                left >= 0
                and right < n
                and s[left] == s[right]
            ):
                left -= 1
                right += 1

            return right - left - 1

        for i in range(n):
            len1 = expand(i, i)
            len2 = expand(i, i + 1)

            length = max(len1, len2)

            if length > max_length:
                max_length = length
                start = i - (length - 1) // 2

        return s[start:start + max_length]