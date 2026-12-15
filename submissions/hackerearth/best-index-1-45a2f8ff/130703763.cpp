#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> a(n), pref(n + 1, 0);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        pref[i + 1] = pref[i] + a[i];
    }

    ll ans = LLONG_MIN;

    for (int i = 0; i < n; i++) {
        int rem = n - i;

        int k = (sqrt(1 + 8.0 * rem) - 1) / 2;
        int take = k * (k + 1) / 2;

        ans = max(ans, pref[i + take] - pref[i]);
    }

    cout << ans;
}