class Solution {
public:
    void backtrack(vector<int>& candidates, int target, int start, vector<int>& current, vector<vector<int>>& result) {
        if (target == 0) {
            result.push_back(current);
            return;
        }

        for (int i = start; i < candidates.size(); i++) {
            if (candidates[i] > target) continue;
            
            current.push_back(candidates[i]);
            backtrack(candidates, target - candidates[i], i, current, result);
            current.pop_back();
        }
    }

    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<vector<int>> result;
        vector<int> current;
        backtrack(candidates, target, 0, current, result);
        return result;
    }
};

/*
-------------------------------------------------------
Problem 39. Combination Sum

Approach : DFS + Backtracking
Pattern  : Combinations, Recursion, Backtracking

Time      : O(N^(T/M)) approximately
Aux Space : O(T/M)

Key Insight:
Build combinations from left to right. Since each
candidate can be selected unlimited times, recurse with
the same index i. Starting the loop from start prevents
generating duplicate combinations in different orders.

-------------------------------------------------------
*/