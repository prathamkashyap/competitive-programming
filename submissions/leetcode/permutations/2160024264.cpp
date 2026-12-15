class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> res;
        vector<int> curr;
        vector<bool> used(nums.size(), false);
        function<void()> dfs = [&]() {
            if (curr.size() == nums.size()) {
                res.push_back(curr);
                return;
            }
            for (int i = 0; i < nums.size(); ++i) {
                if (used[i]) continue;
                used[i] = true;
                curr.push_back(nums[i]);
                dfs();
                curr.pop_back();
                used[i] = false;
            }
        };
        dfs();
        return res;
    }
};

/*
-------------------------------------------------------
Problem 46. Permutations

Approach : DFS + Backtracking
Pattern  : Permutation, Recursion, Backtracking

Time      : O(n × n!)
Aux Space : O(n)

Key Insight:
At every level, choose one unused element. Mark it as
used, recursively build the remaining permutation, then
undo the choice during backtracking. Since every element
must appear exactly once, a permutation is complete when
its size becomes n.

-------------------------------------------------------
*/