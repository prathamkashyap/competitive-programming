#include <iostream>

using namespace std;

using ll = long long;

const ll d[14][4] = {
    {2, 3, 7, 42},
    {2, 3, 8, 24},
    {2, 3, 9, 18},
    {2, 3, 10, 15},
    {2, 3, 12, 12},
    {2, 4, 5, 20},
    {2, 4, 6, 12},
    {2, 4, 8, 8},
    {2, 5, 5, 10},
    {2, 6, 6, 6},
    {3, 3, 4, 12},
    {3, 3, 6, 6},
    {3, 4, 4, 6},
    {4, 4, 4, 4}
};

void solve() {
    ll n;
    cin >> n;

    ll best = -1;

    for (int i = 0; i < 14; ++i) {
        if (n % d[i][0] != 0 ||
            n % d[i][1] != 0 ||
            n % d[i][2] != 0 ||
            n % d[i][3] != 0)
            continue;

        ll x = d[i][0] * d[i][1] * d[i][2] * d[i][3];
        ll p = n * n * n * n / x;

        best = max(best, p);
    }

    cout << best << '\n';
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