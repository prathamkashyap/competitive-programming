#include <iostream>
#include <cstdint>

using namespace std;

using ll = long long;

const ll MOD = 1000000007;

void solve() {
    ll n;
    cin >> n;

    ll ans = 0;

    for (int j = 1; j < 60; ++j) {
        ll p = 1LL << j;

        if (p >= n)
            break;

        ll r = n - p;
        int lg = 63 - __builtin_clzll(r);
        int c = min(j, lg + 1);

        ll pw = 1LL << c;

        ans = (ans + (1LL * c % MOD) * (p % MOD) + pw - 1) % MOD;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}