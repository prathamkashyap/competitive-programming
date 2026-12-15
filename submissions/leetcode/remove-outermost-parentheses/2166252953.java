/*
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
*/

class Solution {
    public String removeOuterParentheses(String s) {
        StringBuilder ans = new StringBuilder();
        int depth = 0;

        for (char ch : s.toCharArray()) {
            if (ch == '(') {
                depth++;

                if (depth > 1)
                    ans.append(ch);
            }
            else {
                depth--;

                if (depth > 0)
                    ans.append(ch);
            }
        }

        return ans.toString();
    }
}