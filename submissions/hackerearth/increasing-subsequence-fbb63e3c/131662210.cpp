#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<ll> a(n);

        ll mx = -1;
        ll mn = 1e18;
        ll secondMx = -1;

        int mxIdx = -1;
        int mnIdx = -1;

        for (int i = 0; i < n; ++i) {
            cin >> a[i];

            if (a[i] > mx) {
                secondMx = mx;
                mx = a[i];
                mxIdx = i;
            } else if (a[i] > secondMx) {
                secondMx = a[i];
            }

            if (a[i] < mn) {
                mn = a[i];
                mnIdx = i;
            }
        }

        // Maximum can be paired with minimum directly.
        if (mxIdx != 0 || mnIdx == 1) {
            cout << mx - mn << '\n';
            continue;
        }

        // n == 2: swapping the two elements gives mx - mn.
        if (n == 2) {
            cout << mx - mn << '\n';
            continue;
        }

        // Maximum is at index 0 and minimum is not at index 1.
        ll mnMid = 1e18;

        for (int i = 1; i <= n - 2; ++i)
            mnMid = min(mnMid, a[i]);

        ll ans = max(secondMx - mn, mx - mnMid);

        cout << ans << '\n';
    }

    return 0;
}