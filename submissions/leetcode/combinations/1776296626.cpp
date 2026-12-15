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