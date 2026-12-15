/*
-------------------------------------------------------
Problem 216. Combination Sum III

Approach : DFS + Backtracking
Pattern  : Recursion, Backtracking, Combinations

Time      : O(2^9 * k)
Aux Space : O(k)
Output    : O(C(9,k) * k)

Key Insight:
Choose numbers from 1 to 9 in increasing order.

For every number:
- Add it to the current combination.
- Reduce k and the remaining target.
- Continue from the next number (i + 1) so that
  numbers are not reused.
- Remove the number when backtracking.

-------------------------------------------------------
*/

class Solution {
public:
    vector<vector<int>> ans;

    void dfs(int start, int k, int target, vector<int>& current) {
        if (k == 0) {
            if (target == 0)
                ans.push_back(current);
            return;
        }

        if (target <= 0)
            return;

        for (int i = start; i <= 9; i++) {
            if (i > target)
                break;

            current.push_back(i);

            dfs(i + 1, k - 1, target - i, current);

            current.pop_back();
        }
    }

    vector<vector<int>> combinationSum3(int k, int n) {
        vector<int> current;

        dfs(1, k, n, current);

        return ans;
    }
};