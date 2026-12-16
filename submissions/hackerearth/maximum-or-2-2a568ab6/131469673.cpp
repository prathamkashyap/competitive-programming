#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        ll k;
        cin >> n >> k;

        vector<ll> a(n);

        for (ll &x : a)
            cin >> x;

        ll ans = 0;

        for (int bit = 61; bit >= 0; --bit) {
            ll mn = LLONG_MAX;
            int idx = -1;
            ll p = 1LL << bit;

            for (int i = 0; i < n; ++i) {
                if ((a[i] >> bit) & 1LL) {
                    mn = 0;
                    idx = i;
                    break;
                }

                ll cost = p - (a[i] & (p - 1));

                if (cost < mn) {
                    mn = cost;
                    idx = i;
                }
            }

            if (mn <= k) {
                k -= mn;
                a[idx] += mn;
                ans |= p;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}