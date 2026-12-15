/*
-------------------------------------------------------
Problem 131. Palindrome Partitioning

Approach : DFS + Backtracking
Pattern  : Recursion, Backtracking, String

Time      : O(n * 2^n)
Aux Space : O(n)
Output    : O(n * 2^n)

Key Insight:
At each index, try every possible substring starting
from that index.

If the substring is a palindrome:
- Add it to the current partition.
- Recurse from the next index.
- Remove it while backtracking.

When we reach the end of the string, store the current
partition in the answer.

-------------------------------------------------------
*/

class Solution {
public:
    vector<vector<string>> ans;
    vector<string> current;

    bool isPalindrome(const string& s, int left, int right) {
        while (left < right) {
            if (s[left] != s[right])
                return false;

            left++;
            right--;
        }

        return true;
    }

    void dfs(const string& s, int start) {
        if (start == s.size()) {
            ans.push_back(current);
            return;
        }

        for (int end = start; end < s.size(); end++) {
            if (!isPalindrome(s, start, end))
                continue;

            current.push_back(s.substr(start, end - start + 1));

            dfs(s, end + 1);

            current.pop_back();
        }
    }

    vector<vector<string>> partition(string s) {
        dfs(s, 0);
        return ans;
    }
};