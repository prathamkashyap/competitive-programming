class Solution {
public:
    vector<vector<int>> res;
    vector<int> current;

    void backtrack(int start, int n, int k) {
        if ((int)current.size() == k) {
            res.push_back(current);
            return;
        }
        for (int i = start; i <= n; i++) {
            current.push_back(i);
            backtrack(i + 1, n, k);
            current.pop_back();
        }
    }

    vector<vector<int>> combine(int n, int k) {
        res.clear();
        current.clear();
        backtrack(1, n, k);
        return res;
    }
};
/*
-------------------------------------------------------
Problem 77. Combinations

Approach : Backtracking
Pattern  : DFS, Combinations

Time      : O(C(n,k) × k)
Aux Space : O(k)

Key Insight:
Build each combination from left to right. After choosing
i, recursively choose only values greater than i by
calling backtrack(i + 1). This prevents duplicate
combinations and ensures every number is used at most once.

-------------------------------------------------------
*/