#include <iostream>
#include <vector>
#include <cstdlib>
#include <climits>

using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n);
    ll sum = 0;

    for (ll &x : a) {
        cin >> x;
        sum += x;
    }

    ll ans = LLONG_MAX;

    for (int mask = 0; mask < (1 << n); ++mask) {
        ll cur = 0;

        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i))
                cur += a[i];
        }

        ll d = llabs(2 * cur - sum);
        ans = min(ans, d * sum);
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