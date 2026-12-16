#include <iostream>

using namespace std;

using ll = long long;

ll sum(ll n, ll k) {
    ll q = n / k;
    return n * (n + 1) / 2 - k * q * (q + 1) / 2;
}

void solve() {
    ll n, k;
    cin >> n >> k;

    ll ans = 0;

    while (n > 0) {
        ans += sum(n, k);

        if (n < k)
            break;

        n /= k;
    }

    cout << ans << '\n';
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