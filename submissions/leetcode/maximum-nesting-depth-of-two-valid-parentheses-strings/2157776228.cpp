/*
-------------------------------------------------------
Problem 1111. Maximum Nesting Depth of Two Valid
Parentheses Strings

Approach : Greedy + Depth Parity
Pattern  : Parentheses, Greedy, Depth Tracking

Time      : O(n)
Aux Space : O(1)
Output    : O(n)

Key Insight:
Assign parentheses according to the parity of the current
nesting depth.

For '(':
    assign = depth % 2
    depth++

For ')':
    depth--
    assign = depth % 2

This distributes alternate nesting levels between the
two subsequences, keeping both valid while minimizing
the maximum nesting depth.

-------------------------------------------------------
*/

class Solution {
public:
    vector<int> maxDepthAfterSplit(string seq) {
        vector<int> ans(seq.size());

        int depth = 0;

        for (int i = 0; i < seq.size(); i++) {
            if (seq[i] == '(') {
                ans[i] = depth % 2;
                depth++;
            }
            else {
                depth--;
                ans[i] = depth % 2;
            }
        }

        return ans;
    }
};