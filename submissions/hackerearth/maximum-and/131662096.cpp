#include <iostream>

using namespace std;

using ll = long long;

ll count(ll n, ll x) {
    if (n < 0)
        return 0;

    ll dp[2] = {0, 1};

    for (int b = 59; b >= 0; --b) {
        ll ndp[2] = {0, 0};

        int nb = (n >> b) & 1;
        int xb = (x >> b) & 1;

        for (int tight = 0; tight <= 1; ++tight) {
            int lim = tight ? nb : 1;

            for (int bit = 0; bit <= lim; ++bit) {
                if (xb && bit == 0)
                    continue;

                int ntight = tight && (bit == nb);
                ndp[ntight] += dp[tight];
            }
        }

        dp[0] = ndp[0];
        dp[1] = ndp[1];
    }

    return dp[0] + dp[1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll a, b;
        cin >> a >> b;

        ll ans = 0;

        for (int bit = 59; bit >= 0; --bit) {
            ll x = ans | (1LL << bit);

            ll cnt = count(b, x) - count(a - 1, x);

            if (cnt >= 2)
                ans = x;
        }

        cout << ans << '\n';
    }

    return 0;
}