/*
-------------------------------------------------------
Problem 301. Remove Invalid Parentheses

Approach : DFS + Backtracking
Pattern  : String, Backtracking, Parentheses

Time      : O(2^p * n)
Aux Space : O(n)
Output    : O(R * n)

Key Insight:
First calculate the minimum number of '(' and ')'
that must be removed.

Then use DFS to decide for every parenthesis whether
to keep it or remove it.

Prune invalid states:
- Never allow balance < 0.
- Never remove more parentheses than required.
- At the end, accept only when all required removals
  are used and balance == 0.

An unordered_set removes duplicate valid strings.

p = number of parentheses
R = number of valid answers

-------------------------------------------------------
*/

class Solution {
public:
    unordered_set<string> result;

    void dfs(const string& s,
             int index,
             int leftRem,
             int rightRem,
             int balance,
             string& current) {

        if (index == s.size()) {
            if (leftRem == 0 &&
                rightRem == 0 &&
                balance == 0) {
                result.insert(current);
            }

            return;
        }

        char ch = s[index];

        if (ch == '(') {
            // Remove this '('
            if (leftRem > 0) {
                dfs(s, index + 1, leftRem - 1,
                    rightRem, balance, current);
            }

            // Keep this '('
            current.push_back(ch);

            dfs(s, index + 1, leftRem,
                rightRem, balance + 1, current);

            current.pop_back();
        }
        else if (ch == ')') {
            // Remove this ')'
            if (rightRem > 0) {
                dfs(s, index + 1, leftRem,
                    rightRem - 1, balance, current);
            }

            // Keep this ')' only if it can be matched
            if (balance > 0) {
                current.push_back(ch);

                dfs(s, index + 1, leftRem,
                    rightRem, balance - 1, current);

                current.pop_back();
            }
        }
        else {
            // Letters are always kept
            current.push_back(ch);

            dfs(s, index + 1, leftRem,
                rightRem, balance, current);

            current.pop_back();
        }
    }

    vector<string> removeInvalidParentheses(string s) {
        int leftRem = 0;
        int rightRem = 0;

        for (char ch : s) {
            if (ch == '(') {
                leftRem++;
            }
            else if (ch == ')') {
                if (leftRem > 0)
                    leftRem--;
                else
                    rightRem++;
            }
        }

        string current;

        dfs(s, 0, leftRem, rightRem, 0, current);

        return vector<string>(result.begin(), result.end());
    }
};