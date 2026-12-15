#include <iostream>
#include <vector>
#include <queue>
#include <functional>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n, m, p;
        cin >> n >> m >> p;

        vector<ll> a(n);

        for (ll &x : a)
            cin >> x;

        ll ans = -1;
        int bl = 0, br = 0, bestLen = 0;

        for (int l = 0; l < n; ++l) {
            priority_queue<ll> small;
            priority_queue<ll, vector<ll>, greater<ll>> large;

            ll x1 = 0, x2 = 0;

            for (int r = l; r < n; ++r) {
                ll x = a[r];

                if ((int)small.size() < m) {
                    small.push(x);
                    x1 ^= x;
                } else if (x < small.top()) {
                    ll y = small.top();
                    small.pop();
                    small.push(x);
                    x1 ^= y ^ x;
                }

                if ((int)large.size() < p) {
                    large.push(x);
                    x2 ^= x;
                } else if (x > large.top()) {
                    ll y = large.top();
                    large.pop();
                    large.push(x);
                    x2 ^= y ^ x;
                }

                int len = r - l + 1;

                if (len < max(m, p))
                    continue;

                ll cur = x1 & x2;

                if (cur > ans ||
                    (cur == ans && len > bestLen) ||
                    (cur == ans && len == bestLen && l < bl)) {
                    ans = cur;
                    bestLen = len;
                    bl = l;
                    br = r;
                }
            }
        }

        cout << bl + 1 << ' ' << br + 1 << ' ' << ans << '\n';
    }

    return 0;
}