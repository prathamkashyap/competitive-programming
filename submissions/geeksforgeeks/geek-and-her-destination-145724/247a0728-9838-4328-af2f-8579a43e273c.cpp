class Solution {
    using ll = long long;
    using i128 = __int128_t;

    const ll MOD = 1000000007;

    i128 prefix(ll x, ll a, ll b) {
        if (x <= 0) return 0;

        i128 ans = (i128)x * (x + 1) / 2;

        if (x > a) {
            ll g = a - b;
            ll y = x - a;
            ll q = y / g;
            ll rem = y % g;

            i128 cycles = (i128)g * q * (q + 1) / 2
                        + (i128)rem * (q + 1);

            ans += 2 * (i128)b * cycles;
        }

        return ans;
    }

public:
    int minTime(int a, int b, int d, int l, int r) {
        ll low = max(0LL, (ll)d - r);
        ll high = max(0LL, (ll)d - l);

        i128 ans = prefix(high, a, b)
                 - prefix(low - 1, a, b)
                 + (ll)r - l + 1;

        return ans % MOD;
    }
};