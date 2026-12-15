/*

## Complexity Analysis

**Time Complexity:** `O(n)`
- Each character is pushed and popped at most once.

**Space Complexity:** `O(1)`
- The stack and auxiliary arrays store at most 26 lowercase letters.

*/

class Solution {
public:
    string removeDuplicateLetters(string s) {
        unordered_map<char, int> last;

        for (int i = 0; i < s.size(); i++) {
            last[s[i]] = i;
        }

        vector<bool> visited(26, false);
        string st;

        for (int i = 0; i < s.size(); i++) {
            char c = s[i];

            if (visited[c - 'a'])
                continue;

            while (!st.empty() && st.back() > c && last[st.back()] > i) {
                visited[st.back() - 'a'] = false;
                st.pop_back();
            }

            st.push_back(c);
            visited[c - 'a'] = true;
        }
        return st;
    }
};