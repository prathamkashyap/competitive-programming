#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll n, m;
    cin >> n >> m;

    bool first = true;

    for (int i = 63; i >= 0; --i) {
        if ((m >> i) & 1LL) {
            if (!first)
                cout << " + ";

            cout << "(" << n << "<<" << i << ")";
            first = false;
        }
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