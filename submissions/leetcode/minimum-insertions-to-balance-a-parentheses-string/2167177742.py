"""
-------------------------------------------------------
Problem 1541. Minimum Insertions to Balance a Parentheses String

Approach : Greedy + Counting
Pattern  : Stack, Greedy, Parentheses

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Every '(' requires two consecutive ')' characters.

For '(':
    Increase the unmatched opening count.

For ')':
    Process a pair of consecutive ')' together.
    If the next character is not ')', insert one.
    If no '(' is available, insert one '('.
    Otherwise, match an existing '('.

Each remaining '(' requires two closing parentheses.

-------------------------------------------------------
"""

class Solution:
    def minInsertions(self, s: str) -> int:
        n = len(s)
        open_count = 0
        ans = 0
        i = 0

        while i < n:
            if s[i] == '(':
                open_count += 1
            else:
                if i + 1 < n and s[i + 1] == ')':
                    i += 1
                else:
                    ans += 1

                if open_count == 0:
                    ans += 1
                else:
                    open_count -= 1

            i += 1

        return ans + 2 * open_count