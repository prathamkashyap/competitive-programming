#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using namespace std;

using ll = long long;

const ll MOD = 1000000007LL;

struct Fenwick {
    int n;
    vector<ll> bit;

    Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void add(int idx, ll val) {
        for (++idx; idx <= n; idx += idx & -idx)
            bit[idx] = (bit[idx] + val) % MOD;
    }

    ll sum(int idx) {
        ll res = 0;

        for (++idx; idx > 0; idx -= idx & -idx)
            res = (res + bit[idx]) % MOD;

        return res;
    }

    ll sumLess(int x, const vector<ll>& c) {
        int idx = lower_bound(c.begin(), c.end(), x) - c.begin();

        if (idx == 0)
            return 0;

        return sum(idx - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> l(n), r(n);
    vector<pair<ll, ll>> a;
    vector<ll> c = {0};

    ll mx = 0;

    for (int i = 0; i < n; ++i) {
        cin >> l[i];
        mx = max(mx, l[i]);
        c.push_back(l[i]);
    }

    for (int i = 0; i < n; ++i) {
        cin >> r[i];
        c.push_back(r[i]);
    }

    for (int i = 0; i < n; ++i)
        a.push_back({l[i], r[i]});

    sort(a.begin(), a.end());
    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());

    Fenwick fw(c.size());

    fw.add(lower_bound(c.begin(), c.end(), 0) - c.begin(), 1);

    priority_queue<
        pair<ll, ll>,
        vector<pair<ll, ll>>,
        greater<pair<ll, ll>>
    > pq;

    ll mi = -(1LL << 60);
    ll ans = 0;

    for (auto [L, R] : a) {
        while (!pq.empty() && pq.top().first < L) {
            mi = max(mi, pq.top().second);
            pq.pop();
        }

        ll now = (
            fw.sumLess(L, c) -
            fw.sumLess(mi, c) +
            MOD
        ) % MOD;

        pq.push({R, L});

        if (R > mx)
            ans = (ans + now * (R % MOD)) % MOD;

        int idx = lower_bound(c.begin(), c.end(), R) - c.begin();
        fw.add(idx, now);
    }

    cout << ans << '\n';

    return 0;
}