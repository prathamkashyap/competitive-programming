
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll minimumTime(ll n) {
    ll low = 0, high = n;

    while (low < high) {
        ll mid = low + (high - low) / 2;
        ll stairs = mid * (mid + 1) / 2;

        if (stairs >= n - mid) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }

    ll x = low;

    auto calculate = [&](ll floor) -> ll {
        ll stairs = floor * (floor + 1) / 2;
        ll elevator = n - floor;

        return max(stairs, elevator) + elevator;
    };

    ll ans = calculate(x);

    if (x > 0) {
        ans = min(ans, calculate(x - 1));
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll n;
        cin >> n;

        cout << minimumTime(n) << '\n';
    }

    return 0;
}
