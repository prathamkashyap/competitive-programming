class Solution {
public:
    int minimumSum(string &s) {
        int n = s.size();
        int last = -1;
        int sum = 0;

        for (int i = 0; i < (n + 1) / 2; i++) {
            char a = s[i];
            char b = s[n - 1 - i];

            if (a != '?' && b != '?' && a != b)
                return -1;

            char c = (a != '?') ? a : b;

            if (c != '?') {
                if (last != -1)
                    sum += abs(c - last);

                last = c;
            }
        }

        return 2 * sum;
    }
};