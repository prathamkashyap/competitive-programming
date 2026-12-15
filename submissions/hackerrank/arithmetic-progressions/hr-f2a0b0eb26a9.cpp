#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;
const ll MOD = 1000003;

ll modPow(ll base, ll exp) {
    ll result = 1;
    base %= MOD;

    while (exp > 0) {
        if (exp & 1)
            result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }

    return result;
}

struct Node {
    ll sumP = 0;
    ll baseProd = 1;
    ll powerProd = 1;
    ll lazy = 0;
};

struct Result {
    ll sumP;
    ll powerProd;
};

class SegmentTree {
    int n;
    vector<Node> tree;

    void pull(int v) {
        tree[v].sumP = tree[v * 2].sumP + tree[v * 2 + 1].sumP;
        tree[v].baseProd = tree[v * 2].baseProd
                         * tree[v * 2 + 1].baseProd % MOD;
        tree[v].powerProd = tree[v * 2].powerProd
                          * tree[v * 2 + 1].powerProd % MOD;
    }

    void apply(int v, int l, int r, ll delta) {
        tree[v].sumP += delta * (r - l + 1LL);
        tree[v].powerProd = tree[v].powerProd
                          * modPow(tree[v].baseProd, delta) % MOD;
        tree[v].lazy += delta;
    }

    void push(int v, int l, int r) {
        if (tree[v].lazy == 0 || l == r)
            return;

        int mid = (l + r) / 2;
        ll delta = tree[v].lazy;

        apply(v * 2, l, mid, delta);
        apply(v * 2 + 1, mid + 1, r, delta);

        tree[v].lazy = 0;
    }

    void build(int v, int l, int r,
               const vector<ll>& d, const vector<ll>& p) {
        if (l == r) {
            tree[v].sumP = p[l];
            tree[v].baseProd = (d[l] % MOD + MOD) % MOD;
            tree[v].powerProd = modPow(tree[v].baseProd, p[l]);
            return;
        }

        int mid = (l + r) / 2;
        build(v * 2, l, mid, d, p);
        build(v * 2 + 1, mid + 1, r, d, p);
        pull(v);
    }

    void update(int v, int l, int r, int ql, int qr, ll delta) {
        if (ql <= l && r <= qr) {
            apply(v, l, r, delta);
            return;
        }

        push(v, l, r);
        int mid = (l + r) / 2;

        if (ql <= mid)
            update(v * 2, l, mid, ql, qr, delta);

        if (qr > mid)
            update(v * 2 + 1, mid + 1, r, ql, qr, delta);

        pull(v);
    }

    Result query(int v, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr)
            return {tree[v].sumP, tree[v].powerProd};

        push(v, l, r);
        int mid = (l + r) / 2;

        if (qr <= mid)
            return query(v * 2, l, mid, ql, qr);

        if (ql > mid)
            return query(v * 2 + 1, mid + 1, r, ql, qr);

        Result a = query(v * 2, l, mid, ql, qr);
        Result b = query(v * 2 + 1, mid + 1, r, ql, qr);

        return {
            a.sumP + b.sumP,
            a.powerProd * b.powerProd % MOD
        };
    }

public:
    SegmentTree(const vector<ll>& d, const vector<ll>& p) {
        n = d.size();
        tree.resize(4 * n);
        build(1, 0, n - 1, d, p);
    }

    void update(int l, int r, ll delta) {
        update(1, 0, n - 1, l, r, delta);
    }

    Result query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> d(n), p(n);

    for (int i = 0; i < n; i++) {
        ll a;
        cin >> a >> d[i] >> p[i];
    }

    vector<ll> fact(MOD);
    fact[0] = 1;

    for (int i = 1; i < MOD; i++)
        fact[i] = fact[i - 1] * i % MOD;

    SegmentTree seg(d, p);

    int q;
    cin >> q;

    while (q--) {
        int type, l, r;
        cin >> type >> l >> r;
        --l;
        --r;

        if (type == 1) {
            ll v;
            cin >> v;
            seg.update(l, r, v);
        } else {
            Result ans = seg.query(l, r);
            ll constant = 0;

            if (ans.sumP > 0 && ans.sumP < MOD)
                constant = fact[ans.sumP] * ans.powerProd % MOD;

            cout << ans.sumP << ' ' << constant << '\n';
        }
    }

    return 0;
}
