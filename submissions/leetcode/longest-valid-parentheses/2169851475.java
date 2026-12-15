/*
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

        i - st.peek()

-------------------------------------------------------
*/

class Solution {
    public int longestValidParentheses(String s) {
        Deque<Integer> st = new ArrayDeque<>();
        st.push(-1);

        int maxLen = 0;

        for (int i = 0; i < s.length(); i++) {
            if (s.charAt(i) == '(') {
                st.push(i);
            }
            else {
                st.pop();

                if (st.isEmpty()) {
                    st.push(i);
                }
                else {
                    maxLen = Math.max(maxLen, i - st.peek());
                }
            }
        }

        return maxLen;
    }
}