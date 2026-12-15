#include <iostream>
#include <vector>
#include <climits>

using namespace std;

using ll = long long;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<ll> a(n);

    for (ll &x : a)
        cin >> x;

    // Minimum prefix sum seen for each remainder.
    vector<ll> mn(m, LLONG_MAX);

    mn[0] = 0;

    ll pref = 0;
    ll best = 0;

    for (int i = 0; i < n; ++i) {
        pref += a[i];

        int rem = pref % m;

        if (mn[rem] != LLONG_MAX)
            best = max(best, pref - mn[rem]);

        mn[rem] = min(mn[rem], pref);
    }

    cout << best / m << '\n';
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