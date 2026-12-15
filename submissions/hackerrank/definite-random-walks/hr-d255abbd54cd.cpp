#include <bits/stdc++.h>

using namespace std;

const int MOD = 998244353;
const int PRIMITIVE_ROOT = 3;

long long modPow(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return res;
}

void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        long long wlen = modPow(PRIMITIVE_ROOT, (MOD - 1) / len);
        if (invert) wlen = modPow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j];
                int v = (int)((1LL * a[i + j + len / 2] * w) % MOD);
                a[i + j] = u + v < MOD ? u + v : u + v - MOD;
                a[i + j + len / 2] = u - v >= 0 ? u - v : u - v + MOD;
                w = (w * wlen) % MOD;
            }
        }
    }

    if (invert) {
        long long inv_n = modPow(n, MOD - 2);
        for (int& x : a) x = (int)((1LL * x * inv_n) % MOD);
    }
}

vector<int> multiply(vector<int> a, vector<int> b) {
    if (a.empty() || b.empty()) return {};
    int res_size = (int)a.size() + (int)b.size() - 1;
    int sz = 1;
    while (sz < res_size) sz <<= 1;
    a.resize(sz, 0);
    b.resize(sz, 0);
    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < sz; i++) {
        a[i] = (int)((1LL * a[i] * b[i]) % MOD);
    }
    ntt(a, true);
    a.resize(res_size);
    return a;
}

// Computes P(x)^k mod x^limit
vector<int> polyPowTrunc(vector<int> p, long long k, int limit) {
    vector<int> res(1, 1);
    if ((int)p.size() > limit) p.resize(limit);
    while (k > 0) {
        if (k & 1) {
            res = multiply(res, p);
            if ((int)res.size() > limit) res.resize(limit);
        }
        k >>= 1;
        if (k > 0) {
            p = multiply(p, p);
            if ((int)p.size() > limit) p.resize(limit);
        }
    }
    res.resize(limit, 0);
    return res;
}

// Computes P(x)^k mod (x^L - 1) for cyclic wrapping on a cycle of length L
vector<int> polyPowCyclic(const vector<int>& p, long long k, int L) {
    vector<int> base(L, 0);
    for (int i = 0; i < (int)p.size(); i++) {
        base[i % L] = (base[i % L] + p[i]) % MOD;
    }
    vector<int> res(L, 0);
    res[0] = 1;

    auto cyclicMul = [&](const vector<int>& a, const vector<int>& b) {
        vector<int> prod = multiply(a, b);
        vector<int> folded(L, 0);
        for (int i = 0; i < (int)prod.size(); i++) {
            folded[i % L] += prod[i];
            if (folded[i % L] >= MOD) folded[i % L] -= MOD;
        }
        return folded;
    };

    while (k > 0) {
        if (k & 1) res = cyclicMul(res, base);
        k >>= 1;
        if (k > 0) base = cyclicMul(base, base);
    }
    return res;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    long long k;
    if (!(cin >> n >> m >> k)) return 0;

    vector<int> f(n + 1);
    vector<vector<int>> rev(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> f[i];
        rev[f[i]].push_back(i);
    }

    vector<int> p(m);
    for (int j = 0; j < m; j++) {
        cin >> p[j];
        p[j] %= MOD;
    }

    // W[s] = probability of taking s total steps after k turns (for 0 <= s <= n)
    vector<int> W = polyPowTrunc(p, k, n + 1);

    // 1. Decompose functional graph into cycles and trees
    vector<int> state(n + 1, 0); // 0: unvisited, 1: visiting, 2: visited
    vector<bool> on_cycle(n + 1, false);
    vector<vector<int>> cycles;

    for (int i = 1; i <= n; i++) {
        if (state[i] != 0) continue;
        int curr = i;
        while (state[curr] == 0) {
            state[curr] = 1;
            curr = f[curr];
        }
        if (state[curr] == 1) {
            vector<int> cyc;
            int node = curr;
            do {
                on_cycle[node] = true;
                cyc.push_back(node);
                node = f[node];
            } while (node != curr);
            cycles.push_back(cyc);
        }
        curr = i;
        while (state[curr] == 1) {
            state[curr] = 2;
            curr = f[curr];
        }
    }

    vector<int> ans(n + 1, 0);

    // 2. Solve for tree nodes via Centroid Decomposition on directed trees
    vector<bool> blocked(n + 1, false);
    for (int i = 1; i <= n; i++) {
        if (on_cycle[i]) blocked[i] = true;
    }

    vector<int> sub_sz(n + 1, 0);
    vector<int> comp_nodes;

    function<void(int)> getSubSize = [&](int u) {
        sub_sz[u] = 1;
        comp_nodes.push_back(u);
        for (int v : rev[u]) {
            if (!blocked[v]) {
                getSubSize(v);
                sub_sz[u] += sub_sz[v];
            }
        }
    };

    function<void(int)> solveTreeComp = [&](int start) {
        // Find root of this tree component
        int root = start;
        while (!blocked[f[root]]) root = f[root];

        comp_nodes.clear();
        getSubSize(root);
        int total = (int)comp_nodes.size();

        // Find centroid
        int centroid = root;
        while (true) {
            int heavy_child = -1;
            for (int v : rev[centroid]) {
                if (!blocked[v] && sub_sz[v] > total / 2) {
                    heavy_child = v;
                    break;
                }
            }
            if (heavy_child == -1) break;
            centroid = heavy_child;
        }

        // Count descendants in centroid's subtree by distance below centroid
        vector<int> desc_cnt;
        function<void(int, int)> collectDesc = [&](int u, int d) {
            if (d >= (int)desc_cnt.size()) desc_cnt.resize(d + 1, 0);
            desc_cnt[d]++;
            for (int v : rev[u]) {
                if (!blocked[v]) collectDesc(v, d + 1);
            }
        };
        collectDesc(centroid, 0);

        // Ancestors from centroid up to root
        vector<int> anc;
        int curr = centroid;
        while (true) {
            anc.push_back(curr);
            if (curr == root) break;
            curr = f[curr];
        }

        int max_d1 = (int)desc_cnt.size() - 1;
        int max_d2 = (int)anc.size() - 1;
        int max_sum = min(n, max_d1 + max_d2);

        // Cross-correlation: sum_{d1} desc_cnt[d1] * W[d1 + d2]
        // Reverse desc_cnt so index (max_d1 - d1) + (d1 + d2) = max_d1 + d2
        vector<int> rev_desc(max_d1 + 1);
        for (int d1 = 0; d1 <= max_d1; d1++) {
            rev_desc[max_d1 - d1] = desc_cnt[d1];
        }
        vector<int> w_slice(W.begin(), W.begin() + max_sum + 1);
        vector<int> conv = multiply(rev_desc, w_slice);

        for (int d2 = 0; d2 <= max_d2; d2++) {
            int idx = max_d1 + d2;
            if (idx < (int)conv.size()) {
                ans[anc[d2]] += conv[idx];
                if (ans[anc[d2]] >= MOD) ans[anc[d2]] -= MOD;
            }
        }

        blocked[centroid] = true;
        for (int v : rev[centroid]) {
            if (!blocked[v]) solveTreeComp(v);
        }
        if (centroid != root) {
            solveTreeComp(root);
        }
    };

    for (int i = 1; i <= n; i++) {
        if (!blocked[i]) {
            solveTreeComp(i);
        }
    }

    // 3. Solve for cycle nodes (cache folded step distribution by cycle length L)
    unordered_map<int, vector<int>> cyclic_W_cache;

    for (const auto& cyc : cycles) {
        int L = (int)cyc.size();
        if (!cyclic_W_cache.count(L)) {
            cyclic_W_cache[L] = polyPowCyclic(p, k, L);
        }
        const vector<int>& W_cyc = cyclic_W_cache[L];

        vector<int> shift_freq(L, 0);

        for (int idx = 0; idx < L; idx++) {
            int c_node = cyc[idx];
            // Cycle node itself has h = 0, entry = idx
            shift_freq[idx]++;

            // Traverse tree attached to c_node
            vector<int> depth_cnt;
            function<void(int, int)> dfsTree = [&](int u, int d) {
                if (d >= (int)depth_cnt.size()) depth_cnt.resize(d + 1, 0);
                depth_cnt[d]++;
                int shift = ((idx - d) % L + L) % L;
                shift_freq[shift]++;
                for (int v : rev[u]) {
                    if (!on_cycle[v]) dfsTree(v, d + 1);
                }
            };

            for (int v : rev[c_node]) {
                if (!on_cycle[v]) dfsTree(v, 1);
            }

            // Subtract invalid overcounts where s < depth(v)
            int max_d = (int)depth_cnt.size() - 1;
            if (max_d >= 1) {
                vector<int> rev_cnt(max_d + 1);
                for (int x = 0; x <= max_d; x++) {
                    rev_cnt[max_d - x] = depth_cnt[x];
                }
                vector<int> w_sub(W.begin(), W.begin() + max_d + 1);
                vector<int> sub_conv = multiply(rev_cnt, w_sub);

                for (int d = 1; d <= max_d; d++) {
                    int overcount = sub_conv[max_d - d];
                    int target = ((idx - d) % L + L) % L;
                    ans[cyc[target]] -= overcount;
                    if (ans[cyc[target]] < 0) ans[cyc[target]] += MOD;
                }
            }
        }

        // Cyclic convolution of shift_freq and W_cyc
        vector<int> cyc_conv = multiply(shift_freq, W_cyc);
        for (int i = 0; i < (int)cyc_conv.size(); i++) {
            int pos = i % L;
            ans[cyc[pos]] += cyc_conv[i];
            if (ans[cyc[pos]] >= MOD) ans[cyc[pos]] -= MOD;
        }
    }

    // Divide each node's total probability weight by n
    long long inv_n = modPow(n, MOD - 2);
    for (int i = 1; i <= n; i++) {
        cout << (1LL * ans[i] * inv_n) % MOD << "\n";
    }

    return 0;
}
