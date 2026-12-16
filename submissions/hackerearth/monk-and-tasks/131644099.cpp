#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n);

    for (ll &x : a)
        cin >> x;

    stable_sort(a.begin(), a.end(), [](ll x, ll y) {
        return __builtin_popcountll(x) < __builtin_popcountll(y);
    });

    for (ll x : a)
        cout << x << ' ';

    cout << '\n';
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