#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    ll a, b;
    cin >> a >> b;

    ll sum = a + b;
    ll ans = 0, p = 1;

    while (a > 0 || b > 0) {
        ll d = (a % 10 + b % 10) % 10;
        ans += d * p;

        a /= 10;
        b /= 10;

        if (a > 0 || b > 0)
            p *= 10;
    }

    cout << (sum >= ans ? sum - ans : ans - sum) << '\n';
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