#include <iostream>
#include <algorithm>

using namespace std;

using ll = long long;

void solve() {
    int n;
    ll p;
    cin >> n >> p;

    ll cost = 0;

    for (int i = 0; i < n; ++i) {
        ll h;
        cin >> h;

        if (i == 0) {
            cost += h;
        } else {
            ll decays = i - 1 + (h % 2 == 0);
            cost += max(0LL, h - decays);
        }
    }

    if (p >= cost)
        cout << "Yes " << p - cost << '\n';
    else
        cout << "No\n";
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