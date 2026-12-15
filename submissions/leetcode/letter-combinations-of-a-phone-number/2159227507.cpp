class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};

        static const vector<string> mp = {
            "",    "",    "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"
        };

        vector<string> res;
        string cur;
        cur.reserve(digits.size());

        function<void(int)> dfs = [&](int i) {
            if (i == (int)digits.size()) {
                res.push_back(cur);
                return;
            }
            int d = digits[i] - '0';
            for (char c : mp[d]) {
                cur.push_back(c);
                dfs(i + 1);
                cur.pop_back();
            }
        };

        dfs(0);
        return res;
    }
};

/*
-------------------------------------------------------
Problem 17. Letter Combinations of a Phone Number

Approach : DFS + Backtracking
Pattern  : Recursion, Backtracking

Time      : O(4^n × n)
Aux Space : O(n)

Key Insight:
For each digit, try every letter mapped to that digit.
Build the current combination recursively. After
returning from the recursive call, remove the last
character to backtrack and try the next letter.

-------------------------------------------------------
*/