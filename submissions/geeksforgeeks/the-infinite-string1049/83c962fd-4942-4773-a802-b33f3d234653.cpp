class Solution {
public:
    char posInfinite(string &s, int pos) {
        long long p = pos;
        vector<long long> len = {(long long)s.size()};

        int step = 1;

        while (len.back() < p) {
            len.push_back(2 * len.back() + step);
            step++;
        }

        for (int i = (int)len.size() - 1; i >= 1; i--) {
            long long prev = len[i - 1];

            if (p <= prev) {
                continue;
            }

            if (p <= prev + i) {
                return '$';
            }

            p = len[i] - p + 1;
        }

        return s[p - 1];
    }
};