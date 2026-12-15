#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<int> a(n);
    int mx = 0;

    for (int &x : a) {
        cin >> x;
        mx = max(mx, x);
    }

    vector<ll> freq(mx + 1, 0), pref(mx + 1, 0);

    for (int x : a)
        ++freq[x];

    for (int i = 1; i <= mx; ++i)
        pref[i] = pref[i - 1] + freq[i];

    ll ans = 0;

    for (int b = 1; b <= mx; ++b) {
        if (freq[b] == 0)
            continue;

        for (ll k = 1; ; ++k) {
            ll l = ((2 * k - 1) * b + 1) / 2;

            if (l > mx)
                break;

            ll r = ((2 * k + 1) * b - 1) / 2;
            r = min(r, (ll)mx);

            ll cnt = pref[r] - pref[l - 1];

            ans += k * freq[b] * cnt;
        }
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