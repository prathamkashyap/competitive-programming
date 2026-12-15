class Solution {
public:
    int maximumGain(string s, int x, int y) {
        if (x < y)
            return maximumGain(string(rbegin(s), rend(s)), y, x);

        int res = 0;
        string t;
        for (char c : s) {
            if (!t.empty() && t.back() == 'a' && c == 'b') {
                t.pop_back();
                res += x;
            } else {
                t.push_back(c);
            }
        }
        // Second pass: remove "ba" with y points
        string u;
        for (char c : t) {
            if (!u.empty() && u.back() == 'b' && c == 'a') {
                u.pop_back();
                res += y;
            } else {
                u.push_back(c);
            }
        }
        return res;
    }
};
