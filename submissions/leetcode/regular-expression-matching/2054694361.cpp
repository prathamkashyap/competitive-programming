class Solution {
public:
    vector<vector<int>> memo;

    bool solve(int i, int j, string &s, string &p) {
        if (j == p.size())
            return i == s.size();

        if (memo[i][j] != -1)
            return memo[i][j];

        bool match = (i < s.size()) &&
                     (s[i] == p[j] || p[j] == '.');

        bool ans;

        if (j + 1 < p.size() && p[j + 1] == '*') {
            ans = solve(i, j + 2, s, p);

            if (match)
                ans = ans || solve(i + 1, j, s, p);
        }
        else {
            ans = match && solve(i + 1, j + 1, s, p);
        }

        return memo[i][j] = ans;
    }

    bool isMatch(string s, string p) {
        memo.assign(s.size() + 1, vector<int>(p.size() + 1, -1));
        return solve(0, 0, s, p);
    }
};