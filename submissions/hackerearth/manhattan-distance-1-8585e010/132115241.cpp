#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll a, b, k;
    cin >> a >> b >> k;

    cout << 1 + 2 * k * (k + 1) << '\n';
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