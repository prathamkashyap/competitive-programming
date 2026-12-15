/*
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
*/

class Solution {
public:
    int scoreOfParentheses(string s) {
        stack<int> st;
        st.push(0);

        for (char ch : s) {
            if (ch == '(') {
                st.push(0);
            }
            else {
                int inner = st.top();
                st.pop();

                int score = (inner == 0) ? 1 : 2 * inner;

                st.top() += score;
            }
        }

        return st.top();
    }
};