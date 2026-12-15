#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128_t;

const ll P1 = 1000000007LL;
const ll P2 = 1000000009LL;

ll modPow(ll a, ll b, ll mod) {
    ll result = 1;

    while (b > 0) {
        if (b & 1) result = (i128)result * a % mod;
        a = (i128)a * a % mod;
        b >>= 1;
    }

    return result;
}

struct DSU {
    vector<int> parent, sz;

    DSU(int n) : parent(n), sz(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return false;

        if (sz[a] < sz[b]) swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];

        return true;
    }
};

struct Edge {
    int u, v;
    ll w;
};

ll determinant(vector<vector<ll>> a, ll mod) {
    int n = a.size();
    ll result = 1;

    for (int i = 0; i < n; i++) {
        int pivot = i;

        while (pivot < n && a[pivot][i] == 0) {
            pivot++;
        }

        if (pivot == n) return 0;

        if (pivot != i) {
            swap(a[pivot], a[i]);
            result = (mod - result) % mod;
        }

        ll value = a[i][i];
        result = (i128)result * value % mod;

        ll inv = modPow(value, mod - 2, mod);

        for (int j = i + 1; j < n; j++) {
            if (a[j][i] == 0) continue;

            ll factor = (i128)a[j][i] * inv % mod;

            for (int k = i; k < n; k++) {
                a[j][k] = (a[j][k] -
                           (i128)factor * a[i][k] % mod + mod) % mod;
            }
        }
    }

    return result;
}

ll spanningTreesMod(int n, const vector<pair<int, int>>& edges, ll mod) {
    if (n <= 1) return 1;

    vector<vector<ll>> lap(n, vector<ll>(n, 0));

    for (auto [u, v] : edges) {
        if (u == v) continue;

        lap[u][u]++;
        lap[v][v]++;
        lap[u][v]--;
        lap[v][u]--;
    }

    vector<vector<ll>> minor(n - 1, vector<ll>(n - 1));

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1; j++) {
            minor[i][j] = (lap[i][j] % mod + mod) % mod;
        }
    }

    return determinant(minor, mod);
}

ll crt(ll a, ll b) {
    static const ll inv = modPow(P1 % P2, P2 - 2, P2);

    ll diff = (b - a + P2) % P2;
    ll t = (i128)diff * inv % P2;

    return (ll)((i128)a + (i128)P1 * t);
}

ll countSpanningTrees(int n, const vector<pair<int, int>>& edges) {
    if (n <= 1) return 1;

    ll a = spanningTreesMod(n, edges, P1);
    ll b = spanningTreesMod(n, edges, P2);

    return crt(a, b);
}

ll countMSTs(int n, vector<Edge> edges) {
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.w < b.w;
    });

    DSU dsu(n);
    ll answer = 1;

    int m = edges.size();

    for (int i = 0; i < m;) {
        int j = i;

        while (j < m && edges[j].w == edges[i].w) {
            j++;
        }

        vector<pair<int, int>> useful;
        vector<int> roots;

        for (int k = i; k < j; k++) {
            int u = dsu.find(edges[k].u);
            int v = dsu.find(edges[k].v);

            if (u == v) continue;

            useful.push_back({u, v});
            roots.push_back(u);
            roots.push_back(v);
        }

        sort(roots.begin(), roots.end());
        roots.erase(unique(roots.begin(), roots.end()), roots.end());

        int sz = roots.size();

        if (sz > 0) {
            unordered_map<int, int> id;
            id.reserve(sz * 2);

            for (int k = 0; k < sz; k++) {
                id[roots[k]] = k;
            }

            DSU temp(sz);
            vector<pair<int, int>> contracted;

            for (auto [u, v] : useful) {
                int a = id[u];
                int b = id[v];

                contracted.push_back({a, b});
                temp.unite(a, b);
            }

            vector<vector<int>> components(sz);

            for (int k = 0; k < sz; k++) {
                components[temp.find(k)].push_back(k);
            }

            vector<vector<pair<int, int>>> componentEdges(sz);

            for (auto [u, v] : contracted) {
                componentEdges[temp.find(u)].push_back({u, v});
            }

            vector<int> local(sz, -1);

            for (int root = 0; root < sz; root++) {
                if (components[root].empty()) continue;

                const auto& vertices = components[root];
                int cnt = vertices.size();

                for (int k = 0; k < cnt; k++) {
                    local[vertices[k]] = k;
                }

                vector<pair<int, int>> edgesForComponent;

                for (auto [u, v] : componentEdges[root]) {
                    edgesForComponent.push_back({local[u], local[v]});
                }

                ll ways = countSpanningTrees(cnt, edgesForComponent);
                answer = (ll)((i128)answer * ways);
            }
        }

        for (int k = i; k < j; k++) {
            dsu.unite(edges[k].u, edges[k].v);
        }

        i = j;
    }

    return answer;
}

string alexFedor(int graph_nodes, vector<int> graph_from,
                 vector<int> graph_to, vector<int> graph_weight) {
    int n = graph_nodes;
    int m = graph_from.size();

    vector<Edge> edges;
    vector<pair<int, int>> allEdges;

    for (int i = 0; i < m; i++) {
        int u = graph_from[i] - 1;
        int v = graph_to[i] - 1;

        edges.push_back({u, v, graph_weight[i]});
        allEdges.push_back({u, v});
    }

    ll total = countSpanningTrees(n, allEdges);
    ll favorable = countMSTs(n, edges);

    ll g = gcd(favorable, total);

    favorable /= g;
    total /= g;

    return to_string(favorable) + "/" + to_string(total);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> from(m), to(m), weight(m);

    for (int i = 0; i < m; i++) {
        cin >> from[i] >> to[i] >> weight[i];
    }

    cout << alexFedor(n, from, to, weight) << '\n';

    return 0;
}
