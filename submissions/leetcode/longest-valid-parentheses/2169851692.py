"""
-------------------------------------------------------
Problem 32. Longest Valid Parentheses

Approach : Stack + Index Tracking
Pattern  : Stack, Parentheses, String

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Store indices of unmatched opening parentheses.

Initialize the stack with -1 as the base index.

For '(':
    Push its index.

For ')':
    Pop the stack.
    If the stack becomes empty, push the current index
    as the new invalid boundary.
    Otherwise, update the maximum length using:

        i - st[-1]

-------------------------------------------------------
"""

class Solution:
    def longestValidParentheses(self, s: str) -> int:
        st = [-1]
        max_len = 0

        for i, ch in enumerate(s):
            if ch == '(':
                st.append(i)
            else:
                st.pop()

                if not st:
                    st.append(i)
                else:
                    max_len = max(max_len, i - st[-1])

        return max_len