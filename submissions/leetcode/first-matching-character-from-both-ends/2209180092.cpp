class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = static_cast<int>(s.size());
        for (int i = 0; i < n; ++i) {
            if (s[i] == s[n - i - 1]) {
                return i;
            }
        }
        return -1;
    }
};