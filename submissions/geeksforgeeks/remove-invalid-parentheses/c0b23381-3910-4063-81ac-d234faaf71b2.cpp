class Solution {
public:
    vector<string> validParenthesis(string s) {
        int leftRemove = 0;
        int rightRemove = 0;

        for (char c : s) {
            if (c == '(') {
                leftRemove++;
            } else if (c == ')') {
                if (leftRemove > 0) {
                    leftRemove--;
                } else {
                    rightRemove++;
                }
            }
        }

        set<string> result;
        string current;

        function<void(int, int, int, int)> dfs =
            [&](int index, int balance, int left, int right) {
                if (index == s.size()) {
                    if (balance == 0 && left == 0 && right == 0) {
                        result.insert(current);
                    }
                    return;
                }

                char c = s[index];

                if (c == '(') {
                    if (left > 0) {
                        dfs(index + 1, balance, left - 1, right);
                    }

                    current.push_back(c);
                    dfs(index + 1, balance + 1, left, right);
                    current.pop_back();

                } else if (c == ')') {
                    if (right > 0) {
                        dfs(index + 1, balance, left, right - 1);
                    }

                    if (balance > 0) {
                        current.push_back(c);
                        dfs(index + 1, balance - 1, left, right);
                        current.pop_back();
                    }

                } else {
                    current.push_back(c);
                    dfs(index + 1, balance, left, right);
                    current.pop_back();
                }
            };

        dfs(0, 0, leftRemove, rightRemove);

        return vector<string>(result.begin(), result.end());
    }
};