/*
-------------------------------------------------------
Problem 678. Valid Parenthesis String

Approach : Greedy + Range of Possible Balances
Pattern  : Parentheses, Greedy

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Maintain the range [low, high] of possible numbers of
currently unmatched '('.

For '(':
    low++
    high++

For ')':
    low--
    high--

For '*':
    low--   -> treat '*' as ')'
    high++  -> treat '*' as '('

low cannot be negative because '*' can also be empty.
If high becomes negative, the string is impossible.

At the end, low == 0 means some valid interpretation
of all '*' exists.

-------------------------------------------------------
*/

class Solution {
public:
    bool checkValidString(string s) {
        int low = 0;
        int high = 0;

        for (char ch : s) {
            if (ch == '(') {
                low++;
                high++;
            }
            else if (ch == ')') {
                low--;
                high--;
            }
            else {
                low--;
                high++;
            }

            low = max(0, low);

            if (high < 0)
                return false;
        }

        return low == 0;
    }
};