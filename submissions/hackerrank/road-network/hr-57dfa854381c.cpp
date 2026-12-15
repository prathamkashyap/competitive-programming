#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 1000000007LL;
const ll INF = LLONG_MAX / 4;

struct Dinic {
    struct Edge {
        int to, rev;
        ll cap;
    };

    int n;
    vector<vector<Edge>> adj;
    vector<int> level, ptr;

    Dinic(int n) : n(n), adj(n), level(n), ptr(n) {}

    void addEdge(int u, int v, ll cap) {
        Edge a = {v, (int)adj[v].size(), cap};
        Edge b = {u, (int)adj[u].size(), cap};

        adj[u].push_back(a);
        adj[v].push_back(b);
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);

        queue<int> q;
        q.push(s);
        level[s] = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (const Edge& e : adj[u]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }

        return level[t] != -1;
    }

    ll dfs(int u, int t, ll pushed) {
        if (u == t || pushed == 0)
            return pushed;

        for (int& i = ptr[u]; i < (int)adj[u].size(); i++) {
            Edge& e = adj[u][i];

            if (e.cap == 0 || level[e.to] != level[u] + 1)
                continue;

            ll flow = dfs(e.to, t, min(pushed, e.cap));

            if (flow == 0)
                continue;

            e.cap -= flow;
            adj[e.to][e.rev].cap += flow;

            return flow;
        }

        return 0;
    }

    ll maxFlow(int s, int t) {
        ll flow = 0;

        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);

            while (true) {
                ll pushed = dfs(s, t, INF);

                if (pushed == 0)
                    break;

                flow += pushed;
            }
        }

        return flow;
    }

    vector<bool> reachable(int s) {
        vector<bool> visited(n, false);
        queue<int> q;

        visited[s] = true;
        q.push(s);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (const Edge& e : adj[u]) {
                if (e.cap > 0 && !visited[e.to]) {
                    visited[e.to] = true;
                    q.push(e.to);
                }
            }
        }

        return visited;
    }
};

int roadNetwork(int road_nodes, vector<int> road_from,
                vector<int> road_to, vector<int> road_weight) {
    int n = road_nodes;
    int m = road_from.size();

    vector<int> parent(n, 0);
    vector<ll> cut(n, 0);

    for (int s = 1; s < n; s++) {
        int t = parent[s];

        Dinic dinic(n);

        for (int i = 0; i < m; i++) {
            int u = road_from[i] - 1;
            int v = road_to[i] - 1;
            ll w = road_weight[i];

            dinic.addEdge(u, v, w);
        }

        ll flow = dinic.maxFlow(s, t);
        vector<bool> side = dinic.reachable(s);

        for (int i = s + 1; i < n; i++) {
            if (parent[i] == t && side[i]) {
                parent[i] = s;
            }
        }

        if (side[parent[t]]) {
            parent[s] = parent[t];
            parent[t] = s;

            cut[s] = cut[t];
            cut[t] = flow;
        } else {
            cut[s] = flow;
        }
    }

    vector<vector<pair<int, ll>>> tree(n);

    for (int i = 1; i < n; i++) {
        tree[i].push_back({parent[i], cut[i]});
        tree[parent[i]].push_back({i, cut[i]});
    }

    ll ans = 1;

    for (int s = 0; s < n; s++) {
        vector<ll> minCut(n, -1);
        queue<int> q;

        minCut[s] = INF;
        q.push(s);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (auto [v, w] : tree[u]) {
                if (minCut[v] != -1)
                    continue;

                minCut[v] = min(minCut[u], w);
                q.push(v);
            }
        }

        for (int v = s + 1; v < n; v++) {
            ans = ans * (minCut[v] % MOD) % MOD;
        }
    }

    return (int)ans;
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

    cout << roadNetwork(n, from, to, weight) << '\n';

    return 0;
}
