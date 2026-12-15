class Solution {
public:
    int countWithout(int n, int d) {
        if (n <= 0)
            return 0;

        string s = to_string(n);
        int len = s.size();
        long long ans = 0;

        for (int digits = 1; digits < len; digits++) {
            long long ways = 9;

            if (d != 0)
                ways = 8;

            for (int i = 1; i < digits; i++)
                ways *= 9;

            ans += ways;
        }

        for (int i = 0; i < len; i++) {
            int cur = s[i] - '0';
            int smaller = 0;

            int start = (i == 0 ? 1 : 0);

            for (int x = start; x < cur; x++) {
                if (x != d)
                    smaller++;
            }

            long long ways = smaller;

            for (int j = i + 1; j < len; j++)
                ways *= 9;

            ans += ways;

            if (cur == d)
                return (int)ans;
        }

        return (int)(ans + 1);
    }
};