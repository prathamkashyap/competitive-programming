#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<ll> u(n), a(n);

    for (ll &x : u)
        cin >> x;

    for (ll &x : a)
        cin >> x;

    unordered_map<ll, ll> best;
    best.reserve(2 * n);

    ll mx1 = 0, mx2 = 0;
    ll id1 = -1, id2 = -1;

    for (int i = 0; i < n; ++i) {
        ll prev = (u[i] == id1 ? mx2 : mx1);
        ll cur = a[i] + prev;

        auto it = best.find(u[i]);

        if (it != best.end() && it->second >= cur)
            continue;

        best[u[i]] = cur;

        if (u[i] == id1) {
            mx1 = cur;
        } else if (u[i] == id2) {
            mx2 = cur;

            if (mx2 > mx1) {
                swap(mx1, mx2);
                swap(id1, id2);
            }
        } else if (cur > mx1) {
            mx2 = mx1;
            id2 = id1;
            mx1 = cur;
            id1 = u[i];
        } else if (cur > mx2) {
            mx2 = cur;
            id2 = u[i];
        }
    }

    cout << mx1 << '\n';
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