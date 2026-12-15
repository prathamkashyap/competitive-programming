class Solution {
public:
    int minFlips(string& s) {
        int flips = 0;

        for (int i = 0; i < s.size(); i++) {
            char expected = (i % 2 == 0) ? '0' : '1';

            if (s[i] != expected) {
                flips++;
            }
        }

        return min(flips, (int)s.size() - flips);
    }
};