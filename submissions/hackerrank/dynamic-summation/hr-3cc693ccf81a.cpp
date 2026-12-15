#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MOD_COUNT = 5;

const int MODS[MOD_COUNT] = {
    908107200,
    247110827,
    259106347,
    1673450759,
    72370439
};

const int PRIMES[26] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41,
    43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97, 101
};

struct Fenwick {
    int n;
    int mod;
    vector<ll> bit1, bit2;

    Fenwick() {}

    Fenwick(int n, int mod) : n(n), mod(mod) {
        bit1.assign(n + 1, 0);
        bit2.assign(n + 1, 0);
    }

    void add(vector<ll>& bit, int idx, ll value) {
        value %= mod;
        if (value < 0)
            value += mod;

        for (; idx <= n; idx += idx & -idx) {
            bit[idx] += value;
            if (bit[idx] >= mod)
                bit[idx] -= mod;
        }
    }

    void rangeAdd(int l, int r, ll value) {
        if (l > r)
            return;

        value %= mod;
        if (value < 0)
            value += mod;

        int L = l + 1;
        int R = r + 1;

        add(bit1, L, value);
        add(bit1, R + 1, -value);

        add(bit2, L, -value * l % mod);
        add(bit2, R + 1, value * (r + 1LL) % mod);
    }

    ll queryBit(const vector<ll>& bit, int idx) const {
        ll result = 0;

        for (; idx > 0; idx -= idx & -idx) {
            result += bit[idx];
            if (result >= mod)
                result %= mod;
        }

        return result % mod;
    }

    ll prefixSum(int pos) const {
        if (pos < 0)
            return 0;

        ll a = queryBit(bit1, pos + 1);
        ll b = queryBit(bit2, pos + 1);

        return (a * (pos + 1LL) + b) % mod;
    }

    ll rangeSum(int l, int r) const {
        if (l > r)
            return 0;

        ll result = prefixSum(r) - prefixSum(l - 1);
        result %= mod;

        if (result < 0)
            result += mod;

        return result;
    }
};

ll modPow(ll a, ll e, int mod) {
    a %= mod;

    ll result = 1;

    while (e > 0) {
        if (e & 1LL)
            result = result * a % mod;

        a = a * a % mod;
        e >>= 1LL;
    }

    return result;
}

ll extendedGcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    ll x1, y1;
    ll g = extendedGcd(b, a % b, x1, y1);

    x = y1;
    y = x1 - (a / b) * y1;

    return g;
}

ll modInverse(ll a, ll mod) {
    ll x, y;
    extendedGcd(a, mod, x, y);

    x %= mod;

    if (x < 0)
        x += mod;

    return x;
}

int getPrimePower(int m, int p) {
    int result = 1;

    while (m % p == 0) {
        result *= p;
        m /= p;
    }

    return result;
}

int findModIndex(int primePower) {
    for (int i = 0; i < MOD_COUNT; i++) {
        if (MODS[i] % primePower == 0)
            return i;
    }

    return -1;
}

// CRT. Here the moduli are pairwise coprime prime powers
// and their product is at most 101.
ll crt(const vector<int>& mods, const vector<int>& residues) {
    ll result = 0;
    ll currentMod = 1;

    for (int i = 0; i < (int)mods.size(); i++) {
        ll m = mods[i];
        ll r = residues[i];

        if (m == 1)
            continue;

        ll diff = (r - result) % m;

        if (diff < 0)
            diff += m;

        ll inv = modInverse(currentMod % m, m);
        ll t = diff * inv % m;

        result += currentMod * t;
        currentMod *= m;

        result %= currentMod;
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> graph(n);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;

        --u;
        --v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    // Root the original tree at node 0.
    int LOG = 1;

    while ((1 << LOG) <= n)
        LOG++;

    vector<int> parent(n, -1);
    vector<int> depth(n, 0);
    vector<int> tin(n), tout(n);
    vector<int> order;
    order.reserve(n);

    vector<pair<int, int>> stack;
    stack.reserve(n);

    stack.push_back({0, 0});

    int timer = 0;

    while (!stack.empty()) {
        int u = stack.back().first;
        int& idx = stack.back().second;

        if (idx == 0) {
            tin[u] = timer++;
            order.push_back(u);
        }

        if (idx == (int)graph[u].size()) {
            tout[u] = timer - 1;
            stack.pop_back();
            continue;
        }

        int v = graph[u][idx++];

        if (v == parent[u])
            continue;

        parent[v] = u;
        depth[v] = depth[u] + 1;

        stack.push_back({v, 0});
    }

    vector<vector<int>> up(LOG, vector<int>(n, -1));

    for (int i = 0; i < n; i++)
        up[0][i] = parent[i];

    for (int j = 1; j < LOG; j++) {
        for (int i = 0; i < n; i++) {
            int p = up[j - 1][i];

            if (p != -1)
                up[j][i] = up[j - 1][p];
        }
    }

    auto isAncestor = [&](int u, int v) {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    };

    auto kthAncestor = [&](int u, int k) {
        for (int j = 0; j < LOG && u != -1; j++) {
            if (k & (1 << j))
                u = up[j][u];
        }

        return u;
    };

    vector<Fenwick> trees;

    for (int i = 0; i < MOD_COUNT; i++)
        trees.emplace_back(n, MODS[i]);

    auto getRanges = [&](int r, int t) {
        vector<tuple<int, int, int>> ranges;

        // Subtree of t when rooted at r.
        if (r == t) {
            ranges.push_back({0, n - 1, 1});
        }
        else if (isAncestor(t, r)) {
            // Whole tree minus the child of t that leads to r.
            int child = kthAncestor(
                r,
                depth[r] - depth[t] - 1
            );

            ranges.push_back({0, n - 1, 1});
            ranges.push_back({
                tin[child],
                tout[child],
                -1
            });
        }
        else {
            ranges.push_back({
                tin[t],
                tout[t],
                1
            });
        }

        return ranges;
    };

    int q;
    cin >> q;

    while (q--) {
        char type;
        cin >> type;

        if (type == 'U') {
            int r, t;
            ll a, b;

            cin >> r >> t >> a >> b;

            --r;
            --t;

            auto ranges = getRanges(r, t);

            for (int j = 0; j < MOD_COUNT; j++) {
                int mod = MODS[j];

                ll value = modPow(a, b, mod);

                value += modPow(a + 1, b, mod);
                value %= mod;

                value += modPow(b + 1, a, mod);
                value %= mod;

                for (auto [l, rr, sign] : ranges) {
                    if (sign == 1)
                        trees[j].rangeAdd(l, rr, value);
                    else
                        trees[j].rangeAdd(l, rr, -value);
                }
            }
        }
        else {
            int r, t, m;

            cin >> r >> t >> m;

            --r;
            --t;

            if (m == 1) {
                cout << 0 << '\n';
                continue;
            }

            auto ranges = getRanges(r, t);

            vector<int> primePowers;
            vector<int> residues;

            int temp = m;

            for (int p : PRIMES) {
                if (temp % p != 0)
                    continue;

                int pp = getPrimePower(temp, p);
                temp /= pp;

                int idx = findModIndex(pp);

                ll value = 0;

                for (auto [l, rr, sign] : ranges) {
                    ll cur = trees[idx].rangeSum(l, rr);

                    if (sign == 1)
                        value += cur;
                    else
                        value -= cur;
                }

                value %= pp;

                if (value < 0)
                    value += pp;

                primePowers.push_back(pp);
                residues.push_back((int)value);
            }

            cout << crt(primePowers, residues) % m << '\n';
        }
    }

    return 0;
}
