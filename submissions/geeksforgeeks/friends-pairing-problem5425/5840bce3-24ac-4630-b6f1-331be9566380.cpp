class Solution {
public:
    int countFriendsPairings(int n) {
        const long long MOD = 1000000007;

        if (n <= 2)
            return n;

        long long a = 1;
        long long b = 2;

        for (int i = 3; i <= n; i++) {
            long long c = (b + (i - 1LL) * a) % MOD;
            a = b;
            b = c;
        }

        return b;
    }
};