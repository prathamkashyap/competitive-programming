#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll n;
    cin >> n;

    ll p = 1;
    int cnt = __builtin_popcountll(n);

    cout << cnt << '\n';

    while (n) {
        if (n & 1)
            cout << p << ' ';

        n >>= 1;

        if (n)
            p *= 3;
    }

    cout << '\n';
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