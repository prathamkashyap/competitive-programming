#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Query {
    int l, r, id, extra;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1);
    int maxA = 0;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        maxA = max(maxA, a[i]);
    }

    vector<vector<int>> adj(n + 1);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int limit = sqrt(maxA) + 1;

    vector<bool> composite(limit + 1, false);
    vector<int> primes;

    for (int i = 2; i <= limit; i++) {
        if (!composite[i]) {
            primes.push_back(i);

            if (1LL * i * i <= limit) {
                for (int j = i * i; j <= limit; j += i) {
                    composite[j] = true;
                }
            }
        }
    }

    vector<vector<pair<int, int>>> divisors(n + 1);
    vector<int> allDivisors;

    for (int i = 1; i <= n; i++) {
        int x = a[i];
        vector<int> factors;

        for (int p : primes) {
            if (1LL * p * p > x) {
                break;
            }

            if (x % p == 0) {
                factors.push_back(p);

                while (x % p == 0) {
                    x /= p;
                }
            }
        }

        if (x > 1) {
            factors.push_back(x);
        }

        int k = factors.size();

        for (int mask = 1; mask < (1 << k); mask++) {
            int product = 1;
            int bits = 0;

            for (int j = 0; j < k; j++) {
                if (mask & (1 << j)) {
                    product *= factors[j];
                    bits++;
                }
            }

            int sign = (bits & 1) ? -1 : 1;

            divisors[i].push_back({product, sign});
            allDivisors.push_back(product);
        }
    }

    sort(allDivisors.begin(), allDivisors.end());

    allDivisors.erase(
        unique(allDivisors.begin(), allDivisors.end()),
        allDivisors.end()
    );

    unordered_map<int, int> divisorId;
    divisorId.reserve(allDivisors.size() * 2 + 1);
    divisorId.max_load_factor(0.7);

    for (int i = 0; i < (int)allDivisors.size(); i++) {
        divisorId[allDivisors[i]] = i;
    }

    for (int i = 1; i <= n; i++) {
        for (auto& [d, sign] : divisors[i]) {
            d = divisorId[d];
        }
    }

    const int LOG = 18;

    vector<array<int, LOG>> up(n + 1);
    vector<int> depth(n + 1, 0);
    vector<int> tin(n + 1), tout(n + 1);
    vector<int> euler(2 * n);

    int timer = 0;

    vector<int> parent(n + 1, 0);
    vector<int> iter(n + 1, 0);

    stack<int> st;
    st.push(1);

    while (!st.empty()) {
        int u = st.top();

        if (iter[u] == 0) {
            tin[u] = timer;
            euler[timer++] = u;

            up[u][0] = parent[u];

            for (int j = 1; j < LOG; j++) {
                up[u][j] = up[up[u][j - 1]][j - 1];
            }
        }

        if (iter[u] < (int)adj[u].size()) {
            int v = adj[u][iter[u]++];

            if (v == parent[u]) {
                continue;
            }

            parent[v] = u;
            depth[v] = depth[u] + 1;

            st.push(v);
        } else {
            tout[u] = timer;
            euler[timer++] = u;
            st.pop();
        }
    }

    auto lca = [&](int u, int v) {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }

        int diff = depth[u] - depth[v];

        for (int j = 0; j < LOG; j++) {
            if (diff & (1 << j)) {
                u = up[u][j];
            }
        }

        if (u == v) {
            return u;
        }

        for (int j = LOG - 1; j >= 0; j--) {
            if (up[u][j] != up[v][j]) {
                u = up[u][j];
                v = up[v][j];
            }
        }

        return up[u][0];
    };

    vector<Query> queries(q);

    for (int i = 0; i < q; i++) {
        int u, v;
        cin >> u >> v;

        if (tin[u] > tin[v]) {
            swap(u, v);
        }

        int w = lca(u, v);

        if (w == u) {
            queries[i] = {tin[u], tin[v], i, 0};
        } else {
            queries[i] = {tout[u], tin[v], i, w};
        }
    }

    int blockSize = max(1, (int)sqrt(2 * n));

    sort(queries.begin(), queries.end(),
         [&](const Query& a, const Query& b) {
             int blockA = a.l / blockSize;
             int blockB = b.l / blockSize;

             if (blockA != blockB) {
                 return blockA < blockB;
             }

             if (blockA & 1) {
                 return a.r > b.r;
             }

             return a.r < b.r;
         });

    vector<int> freq(allDivisors.size(), 0);
    vector<bool> active(n + 1, false);

    ll currentAnswer = 0;
    ll currentSize = 0;

    auto countCoprime = [&](int u) -> ll {
        ll result = currentSize;

        for (auto [id, sign] : divisors[u]) {
            result += 1LL * sign * freq[id];
        }

        return result;
    };

    auto toggle = [&](int u) {
        if (!active[u]) {
            currentAnswer += countCoprime(u);

            for (auto [id, sign] : divisors[u]) {
                freq[id]++;
            }

            currentSize++;
            active[u] = true;
        } else {
            for (auto [id, sign] : divisors[u]) {
                freq[id]--;
            }

            currentSize--;
            currentAnswer -= countCoprime(u);

            active[u] = false;
        }
    };

    vector<ll> ans(q);

    int L = 0;
    int R = -1;

    for (const Query& query : queries) {
        while (L > query.l) {
            toggle(euler[--L]);
        }

        while (R < query.r) {
            toggle(euler[++R]);
        }

        while (L < query.l) {
            toggle(euler[L++]);
        }

        while (R > query.r) {
            toggle(euler[R--]);
        }

        if (query.extra != 0) {
            toggle(query.extra);
        }

        ans[query.id] = currentAnswer;

        if (query.extra != 0) {
            toggle(query.extra);
        }
    }

    for (ll result : ans) {
        cout << result << '\n';
    }

    return 0;
}
