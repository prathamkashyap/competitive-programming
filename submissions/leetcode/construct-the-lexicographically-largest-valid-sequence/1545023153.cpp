class Solution {
public:
    bool backtrack(vector<int> &res, int n, int index, vector<bool> &used) {
    if (index == res.size()) return true;
    if (res[index] != 0) return backtrack(res, n, index + 1, used);

    for (int num = n; num >= 1; --num) {
        if (used[num]) continue;

        int secondIndex = (num == 1) ? index : index + num;
        if (secondIndex < res.size() && res[secondIndex] == 0) {
            res[index] = res[secondIndex] = num;
            used[num] = true;

            if (backtrack(res, n, index + 1, used)) return true;

            res[index] = res[secondIndex] = 0;
            used[num] = false;
        }
    }
    return false;
    }

    vector<int> constructDistancedSequence(int n) {
        vector<int> res(2 * n - 1, 0);
        vector<bool> used(n+1, false);
        backtrack(res, n, 0, used);
        return res;
    }
};