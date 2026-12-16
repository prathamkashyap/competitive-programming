#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll c, n;
    cin >> c >> n;

    ll need = n * (n + 1) / 2;

    if (c < need) {
        cout << c << '\n';
        return;
    }

    cout << (c - need) % n << '\n';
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