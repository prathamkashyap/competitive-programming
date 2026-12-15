/*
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
*/

class Solution {
    public int minInsertions(String s) {
        int n = s.length();
        int open = 0;
        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (s.charAt(i) == '(') {
                open++;
            }
            else {
                if (i + 1 < n && s.charAt(i + 1) == ')') {
                    i++;
                }
                else {
                    ans++;
                }

                if (open == 0)
                    ans++;
                else
                    open--;
            }
        }

        return ans + 2 * open;
    }
}