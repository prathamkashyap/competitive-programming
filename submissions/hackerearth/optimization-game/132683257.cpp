#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    ll carry = 0;
    ll ans = 0;

    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;

        ll total = x + carry;

        ans += total % 2;
        carry = total / 2;
    }

    while (carry > 0) {
        ans += carry % 2;
        carry /= 2;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        solve();
    }

    return 0;
}