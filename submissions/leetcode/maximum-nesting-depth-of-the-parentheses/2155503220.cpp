/*
-------------------------------------------------------
Problem 1614. Maximum Nesting Depth of the Parentheses

Approach : Simulation
Pattern  : String, Parentheses, Counting

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Maintain the current nesting depth.

For '(':
    Increase the current depth and update the maximum.

For ')':
    Decrease the current depth.

The maximum value reached by the current depth is the
maximum nesting depth.

-------------------------------------------------------
*/

class Solution {
public:
    int maxDepth(string s) {
        int depth = 0;
        int ans = 0;

        for (char ch : s) {
            if (ch == '(') {
                depth++;
                ans = max(ans, depth);
            }
            else if (ch == ')') {
                depth--;
            }
        }

        return ans;
    }
};