/*

-------------------------------------------------------
Problem 224. Basic Calculator

Approach : Stack
Pattern  : Stack, String

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Maintain the current result, current number, and current
sign while scanning the expression. When encountering
'(', save the current result and sign on a stack and
start evaluating the subexpression independently. Upon
')', complete the subexpression and combine it with the
previous context stored on the stack.

-------------------------------------------------------

*/

class Solution {
public:
    int calculate(string s) {
        stack<int> st;

        long long result = 0;
        long long number = 0;
        long long sign = 1;

        for (char c : s) {
            if (isdigit(c)) {
                number = number * 10 + (c - '0');
            }

            else if (c == '+') {
                result += sign * number;
                number = 0;
                sign = 1;
            }

            else if (c == '-') {
                result += sign * number;
                number = 0;
                sign = -1;
            }

            else if (c == '(') {
                st.push(result);
                st.push(sign);
                
                result = 0;
                sign = 1;
            }

            else if (c == ')') {
                result += sign * number;
                number = 0;

                result *= st.top();
                st.pop();

                result += st.top();
                st.pop();
            }
        }

        result += sign * number;

        return result;
    }
};