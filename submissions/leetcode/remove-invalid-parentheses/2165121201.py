"""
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

A set removes duplicate valid strings.

p = number of parentheses
R = number of valid answers

-------------------------------------------------------
"""

class Solution:
    def removeInvalidParentheses(self, s: str) -> list[str]:
        result = set()

        left_rem = 0
        right_rem = 0

        for ch in s:
            if ch == '(':
                left_rem += 1
            elif ch == ')':
                if left_rem > 0:
                    left_rem -= 1
                else:
                    right_rem += 1

        def dfs(index: int,
                left_rem: int,
                right_rem: int,
                balance: int,
                current: list[str]) -> None:

            if index == len(s):
                if left_rem == 0 and right_rem == 0 and balance == 0:
                    result.add("".join(current))

                return

            ch = s[index]

            if ch == '(':
                if left_rem > 0:
                    dfs(index + 1,
                        left_rem - 1,
                        right_rem,
                        balance,
                        current)

                current.append(ch)

                dfs(index + 1,
                    left_rem,
                    right_rem,
                    balance + 1,
                    current)

                current.pop()

            elif ch == ')':
                if right_rem > 0:
                    dfs(index + 1,
                        left_rem,
                        right_rem - 1,
                        balance,
                        current)

                if balance > 0:
                    current.append(ch)

                    dfs(index + 1,
                        left_rem,
                        right_rem,
                        balance - 1,
                        current)

                    current.pop()

            else:
                current.append(ch)

                dfs(index + 1,
                    left_rem,
                    right_rem,
                    balance,
                    current)

                current.pop()

        dfs(0, left_rem, right_rem, 0, [])

        return list(result)