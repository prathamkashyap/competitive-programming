#include <iostream>
using namespace std;

using ll = long long;

ll solve(int n) {
    ll sum = 0, xr = 0;

    for (int i = 0; i < n; ++i) {
        ll x;
        cin >> x;
        sum += x;
        xr |= x;
    }

    return sum - xr;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    ll r1 = solve(n);
    ll r2 = solve(n);

    if (r1 > r2)
        cout << 1 << ' ' << r1 - r2 << '\n';
    else if (r2 > r1)
        cout << 2 << ' ' << r2 - r1 << '\n';
    else
        cout << 1 << '\n';

    return 0;
}