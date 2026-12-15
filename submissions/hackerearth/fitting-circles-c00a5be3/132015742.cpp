#include <iostream>
#include <algorithm>

using namespace std;
using ll = long long;

void solve() {
    ll a, b;
    cin >> a >> b;
    cout << max(a, b) / min(a, b) << '\n';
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