"""
-------------------------------------------------------
Problem 856. Score of Parentheses

Approach : Stack
Pattern  : Stack, Parentheses

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Maintain the score of each currently open parenthesis
level.

For '(':
    Push 0 to start a new level.

For ')':
    Pop the current level's score.
    If it is 0, the substring is "()" and contributes 1.
    Otherwise, it contributes 2 * score.

    Add the resulting score to the parent level.

-------------------------------------------------------
"""

class Solution:
    def scoreOfParentheses(self, s: str) -> int:
        st = [0]

        for ch in s:
            if ch == '(':
                st.append(0)
            else:
                inner = st.pop()

                score = 1 if inner == 0 else 2 * inner

                st[-1] += score

        return st[0]