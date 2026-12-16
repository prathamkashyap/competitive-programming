#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

ll getCount(const vector<ll>& a, ll l, ll r) {
    if (l > r)
        return 0;

    return upper_bound(a.begin(), a.end(), r)
         - lower_bound(a.begin(), a.end(), l);
}

bool has(const vector<ll>& a, ll x) {
    return binary_search(a.begin(), a.end(), x);
}

ll countBalls(ll mid, ll t, const vector<ll>& le,
              const vector<ll>& ri) {
    ll cnt = getCount(ri, 1 - t, mid - t);
    cnt += getCount(le, 1 + t, mid + t);

    if (has(ri, -t) || has(le, t))
        ++cnt;

    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll L;
    int n, q;
    cin >> L >> n >> q;

    vector<ll> s(n), d(n);

    for (ll &x : s) {
        cin >> x;
        --x;
    }

    for (ll &x : d)
        cin >> x;

    ll D = L - 1;
    ll period = 2 * D;

    vector<ll> le, ri;
    le.reserve(3 * n);
    ri.reserve(3 * n);

    for (int i = 0; i < n; ++i) {
        ll x = s[i];

        if (d[i] == 0) {
            le.push_back(x);
            ri.push_back(-x);

            le.push_back(-2 * D + x);
            ri.push_back(-2 * D - x);

            ri.push_back(2 * D - x);
            le.push_back(2 * D + x);
        } else {
            ri.push_back(x);
            le.push_back(-x);

            ri.push_back(-2 * D + x);
            le.push_back(-2 * D - x);

            le.push_back(2 * D - x);
            ri.push_back(2 * D + x);
        }
    }

    sort(le.begin(), le.end());
    sort(ri.begin(), ri.end());

    while (q--) {
        ll t;
        int p;
        cin >> t >> p;

        t %= period;

        ll lo = -1, hi = D;

        while (lo + 1 < hi) {
            ll mid = lo + (hi - lo) / 2;

            if (countBalls(mid, t, le, ri) >= p)
                hi = mid;
            else
                lo = mid;
        }

        cout << hi + 1 << '\n';
    }

    return 0;
}