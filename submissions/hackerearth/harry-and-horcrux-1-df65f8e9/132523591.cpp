#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

using ll = long long;

const ll MOD = 1000000007;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n);

    for (ll &x : a)
        cin >> x;

    sort(a.rbegin(), a.rend());

    ll ans = 0, fact = 1;

    for (int i = 0; i < n; ++i) {
        fact = fact * (i + 1) % MOD;
        ans = (ans + a[i] % MOD * fact) % MOD;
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