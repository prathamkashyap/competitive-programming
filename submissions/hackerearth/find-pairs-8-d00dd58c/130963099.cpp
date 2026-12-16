#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll l, r;
    cin >> n >> l >> r;

    vector<ll> odd, even;

    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;

        if (x & 1)
            odd.push_back(x);
        else
            even.push_back(x);
    }

    sort(even.begin(), even.end());

    ll ans = 0;

    for (ll x : odd) {
        ll lo = l - x;
        ll hi = r - x;

        auto it1 = lower_bound(even.begin(), even.end(), lo);
        auto it2 = upper_bound(even.begin(), even.end(), hi);

        ans += it2 - it1;
    }

    cout << ans << '\n';

    return 0;
}