/*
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
*/

class Solution {
    public int minAddToMakeValid(String s) {
        int open = 0;
        int ans = 0;

        for (char ch : s.toCharArray()) {
            if (ch == '(') {
                open++;
            }
            else {
                if (open > 0)
                    open--;
                else
                    ans++;
            }
        }

        return ans + open;
    }
}