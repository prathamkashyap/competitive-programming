#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

ll solve(const vector<ll>& a) {
    ll sum = 0;
    ll xr = 0;

    for (ll x : a) {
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

    vector<ll> a(n), b(n);

    for (ll &x : a)
        cin >> x;

    for (ll &x : b)
        cin >> x;

    ll r1 = solve(a);
    ll r2 = solve(b);

    if (r1 > r2)
        cout << 1 << ' ' << r1 - r2 << '\n';
    else if (r2 > r1)
        cout << 2 << ' ' << r2 - r1 << '\n';
    else
        cout << 1 << '\n';

    return 0;
}