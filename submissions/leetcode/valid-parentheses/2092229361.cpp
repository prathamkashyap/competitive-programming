/*

-------------------------------------------------------
Problem 20. Valid Parentheses

Approach : Stack
Pattern  : Stack, String

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Traverse the string from left to right. Push every
opening bracket onto a stack. For each closing bracket,
ensure the stack is non-empty and its top contains the
matching opening bracket. At the end, the stack must be
empty for the string to be valid.

-------------------------------------------------------

*/

class Solution {
public:
    bool isValid(string s) {
        stack<char> st;
        for (char c : s) {
            if (c == '(' || c == '{' || c == '[') {
                st.push(c);
            } else {
                if (st.empty()) return false;
                
                char top = st.top();
                if ((c == ')' && top == '(') ||
                    (c == '}' && top == '{') ||
                    (c == ']' && top == '[')) {
                    st.pop();
                } else {
                    return false;
                }
            }
        }
        return st.empty();
    }
};