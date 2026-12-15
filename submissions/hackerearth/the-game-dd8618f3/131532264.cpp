#include <iostream>
using namespace std;

using ll = long long;

ll solve(ll n) {
    ll p = 1;

    while (p * 2 <= n)
        p *= 2;

    if (n == p)
        return n;

    return 2 * (n - p);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll n;
        cin >> n;

        cout << solve(n) << '\n';
    }

    return 0;
}