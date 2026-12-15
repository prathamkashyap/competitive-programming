/*
-------------------------------------------------------
Problem 150. Evaluate Reverse Polish Notation

Approach : Stack
Pattern  : Stack

Time      : O(n)
Aux Space : O(n)
Output    : O(1)

Key Insight:
Traverse the tokens from left to right. Push operands
onto a stack. When an operator is encountered, pop the
top two operands, apply the operation in the correct
order (left operand first, right operand second), and
push the result back onto the stack. The remaining
element in the stack is the final answer.

-------------------------------------------------------

*/

class Solution {
public:
    int evalRPN(vector<string>& tokens) {
        stack<int> st;

        for (string token : tokens) {
            if (token == "+" || token == "-" || token == "*" || token == "/") {
                int b = st.top();
                st.pop();
                int a = st.top();
                st.pop();

                if (token == "+")
                    st.push(a+b);
                else if(token == "-")
                    st.push(a-b);
                else if (token == "*")
                    st.push(a*b);
                else
                    st.push(a/b);
            }
            else {
                st.push(stoi(token));
            }
        }
        return st.top();
    }
};