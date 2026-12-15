#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll n, m;
    cin >> n >> m;

    ll ans = 0;

    while (n > 0) {
        ll k = (n + 1) / 2;

        ans = (ans + (k % m) * (k % m)) % m;

        n /= 2;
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