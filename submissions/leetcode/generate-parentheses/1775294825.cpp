// Approach 1
// class Solution {
// public:
//     void backtrack(int open, int close, int n, string current, vector<string>& result) {
//         if (current.size() == 2 * n) {
//             result.push_back(current);
//             return;
//         }

//         if (open < n)
//             backtrack(open + 1, close, n, current + "(", result);

//         if (close < open)
//             backtrack(open, close + 1, n, current + ")", result);
//     }

//     vector<string> generateParenthesis(int n) {
//         vector<string> result;
//         result.reserve(1 << n);
//         std::string current;
//         backtrack(0, 0, n, current, result);
//         return result;
//     }
// };

// Approach 2
class Solution {
public:
    void backtrack(int open, int close, int n, string& current, vector<string>& result) {
        if (open == n && close == n) {
            result.push_back(current);
            return;
        }
        if (open < n) {
            current.push_back('(');
            backtrack(open + 1, close, n, current, result);
            current.pop_back();
        }
        if (close < open) {
            current.push_back(')');
            backtrack(open, close + 1, n, current, result);
            current.pop_back();
        }
    }

    vector<string> generateParenthesis(int n) {
        vector<string> result;
        string current;
        backtrack(0, 0, n, current, result);
        return result;
    }
};