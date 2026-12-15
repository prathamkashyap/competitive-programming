#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

using ll = long long;

void solve() {
    int n, k;
    cin >> n >> k;

    vector<ll> a(n);

    for (ll &x : a)
        cin >> x;

    vector<int> b(k);

    for (int &x : b)
        cin >> x;

    ll dpMin = 0, dpMax = 0;
    ll prevMin = 0, prevMax = 0;

    int l = 0;

    for (int i = 0; i < k; ++i) {
        int r = b[i] - 1;

        ll mn = LLONG_MAX;
        ll mx = LLONG_MIN;

        for (int j = l; j <= r; ++j) {
            mn = min(mn, a[j]);
            mx = max(mx, a[j]);
        }

        if (i == 0) {
            prevMin = mn;
            prevMax = mx;
        } else {
            ll newMin = max(
                dpMin + abs(prevMin - mn),
                dpMax + abs(prevMax - mn)
            );

            ll newMax = max(
                dpMin + abs(prevMin - mx),
                dpMax + abs(prevMax - mx)
            );

            dpMin = newMin;
            dpMax = newMax;

            prevMin = mn;
            prevMax = mx;
        }

        l = r + 1;
    }

    cout << max(dpMin, dpMax) << '\n';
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