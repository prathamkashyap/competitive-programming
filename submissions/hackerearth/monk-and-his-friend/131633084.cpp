#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll p, m;
    cin >> p >> m;

    cout << __builtin_popcountll(p ^ m) << '\n';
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