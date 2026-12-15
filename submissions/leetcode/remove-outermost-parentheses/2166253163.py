"""
-------------------------------------------------------
Problem 1021. Remove Outermost Parentheses

Approach : Depth Counting
Pattern  : Parentheses, String, Simulation

Time      : O(n)
Aux Space : O(1)
Output    : O(n)

Key Insight:
Track the current nesting depth.

For '(':
    Increase depth.
    Keep it only if depth > 1.

For ')':
    Decrease depth.
    Keep it only if depth > 0.

The skipped '(' and ')' are exactly the outermost
parentheses of each primitive substring.

-------------------------------------------------------
"""

class Solution:
    def removeOuterParentheses(self, s: str) -> str:
        ans = []
        depth = 0

        for ch in s:
            if ch == '(':
                depth += 1

                if depth > 1:
                    ans.append(ch)
            else:
                depth -= 1

                if depth > 0:
                    ans.append(ch)

        return ''.join(ans)