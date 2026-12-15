#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll n;
    cin >> n;

    ll x = n;
    ll p = 1;

    cout << __builtin_popcountll(x) << '\n';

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