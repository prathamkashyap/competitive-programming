#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

using ll = long long;

ll ceilSqrt(ll x) {
    ll l = 0, r = 2000000000LL;

    while (l < r) {
        ll mid = l + (r - l) / 2;

        if ((__int128)mid * mid >= x)
            r = mid;
        else
            l = mid + 1;
    }

    return l;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<ll> x(n), d(n);

    for (ll &v : x)
        cin >> v;

    for (int i = 0; i < n; i++) {
        ll y;
        cin >> y;

        d[i] = x[i] * x[i] + y * y;
    }

    sort(d.begin(), d.end());

    cout << ceilSqrt(d[k - 1]) << '\n';

    return 0;
}
