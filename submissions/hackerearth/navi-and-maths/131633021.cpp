#include <iostream>
#include <vector>
#include <cstdint>

using namespace std;

using ll = long long;

const ll MOD = 1000000007;

ll power(ll a, ll b) {
    ll res = 1;

    while (b) {
        if (b & 1)
            res = res * a % MOD;

        a = a * a % MOD;
        b >>= 1;
    }

    return res;
}

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n);

    for (ll &x : a)
        cin >> x;

    ll ans = 0;

    for (int mask = 1; mask < (1 << n); ++mask) {
        ll sum = 0;
        ll mul = 1;
        int cnt = 0;

        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                sum = (sum + a[i]) % MOD;
                mul = mul * a[i] % MOD;
                ++cnt;
            }
        }

        if (cnt < 2)
            continue;

        ll cur = mul * power(sum, MOD - 2) % MOD;
        ans = max(ans, cur);
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    for (int tc = 1; tc <= t; ++tc) {
        cout << "Case #" << tc << ": ";
        solve();
    }

    return 0;
}