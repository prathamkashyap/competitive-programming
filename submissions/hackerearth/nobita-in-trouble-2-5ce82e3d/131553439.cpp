#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll n;
    cin >> n;

    ll p = 1;
    int cnt = 0;
    ll x = n;

    while (x) {
        if (x & 1LL)
            cnt++;

        x >>= 1;
    }

    cout << cnt << '\n';

    x = n;
    p = 1;
    bool first = true;

    while (x) {
        if (x & 1LL) {
            if (!first)
                cout << ' ';

            cout << p;
            first = false;
        }

        x >>= 1;

        if (x)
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