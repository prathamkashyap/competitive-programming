#include <iostream>
using namespace std;

using ll = long long;

void solve() {
    ll n;
    cin >> n;

    if (n % 4 == 3) {
        cout << 0 << '\n';
    } else if (n % 4 == 0) {
        cout << 1 << ' ' << n << '\n';
    } else if (n % 4 == 1) {
        cout << 1 << ' ' << 1 << '\n';
    } else {
        cout << 2 << ' ' << n << ' ' << 1 << '\n';
    }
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