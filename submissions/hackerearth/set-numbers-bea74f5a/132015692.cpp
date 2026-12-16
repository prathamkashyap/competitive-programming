#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll n;
    cin >> n;

    ll ans = 1;

    while ((ans << 1 | 1) <= n)
        ans = (ans << 1) | 1;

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