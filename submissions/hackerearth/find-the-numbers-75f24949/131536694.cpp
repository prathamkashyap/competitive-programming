#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> a(n);

    ll x = 0;

    for (ll &v : a) {
        cin >> v;
        x ^= v;
    }

    ll bit = x & -x;

    ll p = 0, q = 0;

    for (ll v : a) {
        if (v & bit)
            p ^= v;
        else
            q ^= v;
    }

    if (p > q)
        swap(p, q);

    cout << p << ' ' << q << '\n';

    return 0;
}