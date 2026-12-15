#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll l, r, s;
    cin >> l >> r >> s;

    ll mn = (l + s - 1) / s;
    ll mx = r / s;

    if (mn > mx)
        cout << "-1 -1\n";
    else
        cout << mn << ' ' << mx << '\n';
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