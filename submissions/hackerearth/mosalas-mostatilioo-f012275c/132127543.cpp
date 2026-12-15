#include <iostream>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    cin >> n;

    ll ans = 0;

    for (ll i = 1; i <= n - 2; ++i) {
        ll rows = (n - i) / 2;
        ll ways = i * (i + 1) / 2;

        ans += rows * ways;
    }

    cout << ans << '\n';

    return 0;
}