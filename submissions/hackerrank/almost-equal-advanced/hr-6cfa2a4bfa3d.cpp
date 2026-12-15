#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

using ll = long long;

struct Query {
    int l, r, id, block;
};

class Fenwick {
    int n;
    vector<int> bit;

public:
    explicit Fenwick(int n) : n(n), bit(n + 1, 0) {}

    void add(int i, int delta) {
        for (; i <= n; i += i & -i)
            bit[i] += delta;
    }

    int sum(int i) const {
        int result = 0;

        for (; i > 0; i -= i & -i)
            result += bit[i];

        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll k;
    cin >> n >> k;

    vector<ll> h(n);

    for (ll &x : h)
        cin >> x;

    vector<ll> vals = h;

    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    int m = vals.size();

    vector<int> pos(n), low(n), high(n);

    for (int i = 0; i < n; i++) {
        pos[i] = lower_bound(
            vals.begin(), vals.end(), h[i]
        ) - vals.begin() + 1;

        low[i] = lower_bound(
            vals.begin(), vals.end(), h[i] - k
        ) - vals.begin();

        high[i] = upper_bound(
            vals.begin(), vals.end(), h[i] + k
        ) - vals.begin();
    }

    int q;
    cin >> q;

    int blockSize = max(
        1, int(n / sqrt((double)max(1, q)))
    );

    vector<Query> queries(q);

    for (int i = 0; i < q; i++) {
        int l, r;
        cin >> l >> r;

        queries[i] = {l, r, i, l / blockSize};
    }

    sort(queries.begin(), queries.end(),
         [](const Query &a, const Query &b) {
        if (a.block != b.block)
            return a.block < b.block;

        if (a.block & 1)
            return a.r > b.r;

        return a.r < b.r;
    });

    Fenwick bit(m);
    vector<ll> ans(q);

    ll pairs = 0;
    int curL = 0, curR = -1;

    auto getCount = [&](int idx) -> int {
        return bit.sum(high[idx]) - bit.sum(low[idx]);
    };

    auto add = [&](int idx) {
        pairs += getCount(idx);
        bit.add(pos[idx], 1);
    };

    auto remove = [&](int idx) {
        bit.add(pos[idx], -1);
        pairs -= getCount(idx);
    };

    for (const Query &qu : queries) {
        while (curL > qu.l)
            add(--curL);

        while (curR < qu.r)
            add(++curR);

        while (curL < qu.l)
            remove(curL++);

        while (curR > qu.r)
            remove(curR--);

        ans[qu.id] = pairs;
    }

    for (ll x : ans)
        cout << x << '\n';

    return 0;
}
