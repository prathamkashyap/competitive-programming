#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, k;
        ll q;
        cin >> n >> k >> q;

        ll mx = LLONG_MIN;
        ll mn = LLONG_MAX;

        for (int i = 0; i < n; ++i) {
            ll x;
            cin >> x;

            mx = max(mx, x);
            mn = min(mn, x);
        }

        ll ans = (k == 1 ? mx : mn);

        if (ans < q)
            cout << ans << '\n';
        else
            cout << "NO\n";
    }

    return 0;
}