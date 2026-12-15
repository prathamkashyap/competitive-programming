#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

void solve() {
    ll n;
    cin >> n;

    vector<ll> ans;
    ll p = 1;

    while (n > 0) {
        if (n & 1)
            ans.push_back(p);

        n >>= 1;

        if (n > 0)
            p *= 3;
    }

    cout << ans.size() << '\n';

    for (ll x : ans)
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