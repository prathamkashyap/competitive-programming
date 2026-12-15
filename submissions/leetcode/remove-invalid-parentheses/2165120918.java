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

A HashSet removes duplicate valid strings.

p = number of parentheses
R = number of valid answers

-------------------------------------------------------
*/

class Solution {
    private Set<String> result = new HashSet<>();

    private void dfs(String s, int index,
                     int leftRem, int rightRem,
                     int balance, StringBuilder current) {

        if (index == s.length()) {
            if (leftRem == 0 &&
                rightRem == 0 &&
                balance == 0) {
                result.add(current.toString());
            }

            return;
        }

        char ch = s.charAt(index);

        if (ch == '(') {
            if (leftRem > 0) {
                dfs(s, index + 1,
                    leftRem - 1, rightRem,
                    balance, current);
            }

            current.append(ch);

            dfs(s, index + 1,
                leftRem, rightRem,
                balance + 1, current);

            current.deleteCharAt(current.length() - 1);
        }
        else if (ch == ')') {
            if (rightRem > 0) {
                dfs(s, index + 1,
                    leftRem, rightRem - 1,
                    balance, current);
            }

            if (balance > 0) {
                current.append(ch);

                dfs(s, index + 1,
                    leftRem, rightRem,
                    balance - 1, current);

                current.deleteCharAt(current.length() - 1);
            }
        }
        else {
            current.append(ch);

            dfs(s, index + 1,
                leftRem, rightRem,
                balance, current);

            current.deleteCharAt(current.length() - 1);
        }
    }

    public List<String> removeInvalidParentheses(String s) {
        result.clear();

        int leftRem = 0;
        int rightRem = 0;

        for (char ch : s.toCharArray()) {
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

        dfs(s, 0, leftRem, rightRem, 0, new StringBuilder());

        return new ArrayList<>(result);
    }
}