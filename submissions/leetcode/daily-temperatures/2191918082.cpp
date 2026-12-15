/*
-------------------------------------------------------
Problem 739. Daily Temperatures

Approach : Monotonic Stack
Pattern  : Stack, Next Greater Element

Time      : O(n)
Aux Space : O(n)
Output    : O(n)

Key Insight:
Maintain a stack of indices whose next warmer day has
not been found yet.

The temperatures corresponding to these indices are
kept in decreasing order.

For the current temperature:
- While it is warmer than the stack top, the current
  day is the next warmer day for that popped index.
- Store the distance between the two indices.
- Push the current index onto the stack.

Each index is pushed and popped at most once.

-------------------------------------------------------
*/

class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();

        vector<int> ans(n, 0);
        stack<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() &&
                   temperatures[i] > temperatures[st.top()]) {

                int prev = st.top();
                st.pop();

                ans[prev] = i - prev;
            }

            st.push(i);
        }

        return ans;
    }
};