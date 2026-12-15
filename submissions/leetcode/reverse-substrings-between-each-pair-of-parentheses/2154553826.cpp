/*
-------------------------------------------------------
Problem 1190. Reverse Substrings Between Each Pair
of Parentheses

Approach : Stack + String Reversal
Pattern  : Stack, String, Parentheses

Time      : O(n^2)
Aux Space : O(n)
Output    : O(n)

Key Insight:
Store the index of every opening parenthesis.

When a closing parenthesis is found:
- The top of the stack gives its matching '('.
- Reverse the characters between the two parentheses.
- Remove both parentheses.

Parentheses are processed from the innermost pair
outward, so reversing at every ')' produces the required
result.

-------------------------------------------------------
*/

class Solution {
public:
    string reverseParentheses(string s) {
        stack<int> st;

        for (int i=0; i<s.size(); i++) {
            if (s[i] == '(')
                st.push(i);
            
            else if (s[i] == ')') {
                int left = st.top();
                st.pop();

                reverse(s.begin() + left + 1, s.begin() + i);

                s.erase(s.begin() + i);
                s.erase(s.begin() + left);

                i -= 2;
            }

        }

        return s;
    }
};
