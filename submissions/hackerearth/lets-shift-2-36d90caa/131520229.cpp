#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll n, m;
    char c;

    cin >> n >> m >> c;

    if (c == 'L')
        n = ((n << m) & 65535) | (n >> (16 - m));
    else
        n = (n >> m) | ((n << (16 - m)) & 65535);

    cout << n << '\n';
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