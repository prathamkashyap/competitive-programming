#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n);

    for (ll &x : a)
        cin >> x;

    ll mx = *max_element(a.begin(), a.end());

    int idx = 0;

    while (a[idx] != mx)
        ++idx;

    set<ll> inc;
    set<ll, greater<ll>> dec;

    for (int i = 0; i <= idx; ++i)
        inc.insert(a[i]);

    for (int i = idx + 1; i < n; ++i)
        dec.insert(a[i]);

    int q;
    cin >> q;

    while (q--) {
        ll val;
        cin >> val;

        if (val == mx || (inc.count(val) && dec.count(val))) {
            cout << inc.size() + dec.size() << '\n';
            continue;
        }

        if (val > mx) {
            inc.insert(val);
            mx = val;
        }
        else {
            if (inc.count(val))
                dec.insert(val);
            else
                inc.insert(val);
        }

        cout << inc.size() + dec.size() << '\n';
    }

    for (auto x : inc)
        cout << x << ' ';

    for (auto x : dec)
        cout << x << ' ';

    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}