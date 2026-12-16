#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<ll> a(n);

    for (ll &x : a)
        cin >> x;

    // Coordinate compression
    vector<ll> v = a;
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());

    int m = v.size();
    const ll INF = LLONG_MAX;

    // bit[j][x] = minimum starting value of a length-j
    // increasing subsequence whose ending value has rank x
    vector<vector<ll>> bit(k + 1, vector<ll>(m + 1, INF));

    auto query = [&](int len, int x) {
        ll ans = INF;

        while (x > 0) {
            ans = min(ans, bit[len][x]);
            x -= x & -x;
        }

        return ans;
    };

    auto update = [&](int len, int x, ll val) {
        while (x <= m) {
            bit[len][x] = min(bit[len][x], val);
            x += x & -x;
        }
    };

    ll ans = -1;

    for (ll x : a) {
        int rank = lower_bound(v.begin(), v.end(), x) - v.begin() + 1;

        // Length 1 subsequence starts at x
        update(1, rank, x);

        for (int len = 2; len <= k; ++len) {
            // Only values strictly smaller than x
            ll start = query(len - 1, rank - 1);

            if (start != INF) {
                update(len, rank, start);

                if (len == k)
                    ans = max(ans, x - start);
            }
        }
    }

    cout << ans << '\n';

    return 0;
}