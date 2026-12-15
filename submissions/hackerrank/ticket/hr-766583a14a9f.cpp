#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct MinCostFlow {
    struct Edge {
        int to, rev, cap;
        ll cost;
    };

    vector<vector<Edge>> adj;

    MinCostFlow(int n) : adj(n) {}

    void addEdge(int u, int v, int cap, ll cost) {
        Edge a = {v, (int)adj[v].size(), cap, cost};
        Edge b = {u, (int)adj[u].size(), 0, -cost};

        adj[u].push_back(a);
        adj[v].push_back(b);
    }

    ll solve(int source, int sink, int required) {
        int n = adj.size();
        const ll INF = LLONG_MAX / 4;

        vector<ll> dist(n);
        vector<int> parent(n), edgeIndex(n);
        vector<bool> inQueue(n);

        ll cost = 0;
        int flow = 0;

        while (flow < required) {
            fill(dist.begin(), dist.end(), INF);
            fill(inQueue.begin(), inQueue.end(), false);

            deque<int> q;
            q.push_back(source);

            dist[source] = 0;
            inQueue[source] = true;

            while (!q.empty()) {
                int u = q.front();
                q.pop_front();
                inQueue[u] = false;

                for (int i = 0; i < (int)adj[u].size(); i++) {
                    Edge& e = adj[u][i];

                    if (e.cap > 0 && dist[e.to] > dist[u] + e.cost) {
                        dist[e.to] = dist[u] + e.cost;
                        parent[e.to] = u;
                        edgeIndex[e.to] = i;

                        if (!inQueue[e.to]) {
                            inQueue[e.to] = true;

                            if (!q.empty() && dist[e.to] < dist[q.front()])
                                q.push_front(e.to);
                            else
                                q.push_back(e.to);
                        }
                    }
                }
            }

            if (dist[sink] == INF)
                break;

            int pushed = required - flow;

            for (int v = sink; v != source; v = parent[v]) {
                pushed = min(pushed, adj[parent[v]][edgeIndex[v]].cap);
            }

            for (int v = sink; v != source; v = parent[v]) {
                Edge& e = adj[parent[v]][edgeIndex[v]];

                e.cap -= pushed;
                adj[v][e.rev].cap += pushed;
            }

            flow += pushed;
            cost += dist[sink] * pushed;
        }

        return cost;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    unordered_map<string, int> id;
    vector<ll> price(k);

    for (int i = 0; i < k; i++) {
        string place;
        cin >> place >> price[i];
        id[place] = i;
    }

    vector<int> destination(n);
    ll totalCost = 0;

    for (int i = 0; i < n; i++) {
        string place;
        cin >> place;

        destination[i] = id[place];
        totalCost += 5 * price[destination[i]];
    }

    int source = 2 * n;
    int sink = source + 1;

    MinCostFlow mcf(2 * n + 2);

    for (int i = 0; i < n; i++) {
        mcf.addEdge(source, i, 1, 0);
        mcf.addEdge(n + i, sink, 1, 0);
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            ll discount = 0;

            if (destination[i] == destination[j]) {
                discount = price[destination[j]];
            }

            mcf.addEdge(i, n + j, 1, -discount);
        }
    }

    int required = n - min(n, m);

    totalCost += mcf.solve(source, sink, required);

    vector<int> next(n, -1);
    vector<int> previous(n, -1);

    for (int i = 0; i < n; i++) {
        for (const auto& e : mcf.adj[i]) {
            if (e.to >= n && e.to < 2 * n && e.cap == 0) {
                int j = e.to - n;

                next[i] = j;
                previous[j] = i;
                break;
            }
        }
    }

    vector<int> window(n);
    int windowId = 0;

    for (int i = 0; i < n; i++) {
        if (previous[i] != -1)
            continue;

        windowId++;

        for (int u = i; u != -1; u = next[u]) {
            window[u] = windowId;
        }
    }

    cout << fixed << setprecision(1) << totalCost / 5.0 << '\n';

    for (int x : window) {
        cout << x << '\n';
    }

    return 0;
}
