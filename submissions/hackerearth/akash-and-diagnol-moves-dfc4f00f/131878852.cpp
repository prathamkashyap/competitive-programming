#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll x, y;
    cin >> x >> y;

    if (x < 0 || y < 0 || y > x)
        cout << -1 << '\n';
    else
        cout << x << '\n';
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