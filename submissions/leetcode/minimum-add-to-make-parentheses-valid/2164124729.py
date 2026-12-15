"""
-------------------------------------------------------
Problem 921. Minimum Add to Make Parentheses Valid

Approach : Greedy + Counting
Pattern  : Parentheses, Greedy

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Maintain the number of unmatched '('.

For '(':
    Increase the unmatched opening count.

For ')':
    If an unmatched '(' exists, match it.
    Otherwise, this ')' needs an extra '(',
    so increase the answer.

After processing the string, every remaining
unmatched '(' needs an extra ')'.

Final answer:
    unmatched ')' + unmatched '('

-------------------------------------------------------
"""

class Solution:
    def minAddToMakeValid(self, s: str) -> int:
        open_count = 0
        ans = 0

        for ch in s:
            if ch == '(':
                open_count += 1
            else:
                if open_count > 0:
                    open_count -= 1
                else:
                    ans += 1

        return ans + open_count