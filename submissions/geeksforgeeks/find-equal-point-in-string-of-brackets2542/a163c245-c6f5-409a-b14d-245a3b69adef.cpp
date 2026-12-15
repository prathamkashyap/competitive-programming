class Solution {
public:
    int findIndex(string &s) {
        int n = s.size();
        int open = 0, close = 0;

        for (char c : s) {
            if (c == ')')
                close++;
        }

        for (int i = 0; i <= n; i++) {
            if (open == close)
                return i;

            if (i < n) {
                if (s[i] == '(')
                    open++;
                else
                    close--;
            }
        }

        return -1;
    }
};