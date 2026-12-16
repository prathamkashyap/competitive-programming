#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <functional>

using namespace std;

struct Edge {
    int to, rev, cap, cost;
};

class MinCostFlow {
    int n;
    vector<vector<Edge>> adj;

public:
    MinCostFlow(int n) : n(n), adj(n) {}

    void addEdge(int u, int v, int cap, int cost) {
        Edge a = {v, (int)adj[v].size(), cap, cost};
        Edge b = {u, (int)adj[u].size(), 0, -cost};

        adj[u].push_back(a);
        adj[v].push_back(b);
    }

    int solve(int s, int t, int need) {
        const int INF = 1000000000;

        vector<int> h(n, 0), dist(n);
        vector<int> pv(n), pe(n);

        int flow = 0, cost = 0;

        while (flow < need) {
            fill(dist.begin(), dist.end(), INF);
            dist[s] = 0;

            priority_queue<
                pair<int, int>,
                vector<pair<int, int>>,
                greater<pair<int, int>>
            > pq;

            pq.push({0, s});

            while (!pq.empty()) {
                auto [d, v] = pq.top();
                pq.pop();

                if (d != dist[v])
                    continue;

                for (int i = 0; i < (int)adj[v].size(); ++i) {
                    Edge &e = adj[v][i];

                    if (e.cap == 0)
                        continue;

                    int nd = d + e.cost + h[v] - h[e.to];

                    if (nd < dist[e.to]) {
                        dist[e.to] = nd;
                        pv[e.to] = v;
                        pe[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }

            if (dist[t] == INF)
                break;

            for (int i = 0; i < n; ++i) {
                if (dist[i] != INF)
                    h[i] += dist[i];
            }

            int add = need - flow;

            for (int v = t; v != s; v = pv[v])
                add = min(add, adj[pv[v]][pe[v]].cap);

            int pathCost = 0;

            for (int v = t; v != s; v = pv[v]) {
                Edge &e = adj[pv[v]][pe[v]];
                pathCost += e.cost;
            }

            for (int v = t; v != s; v = pv[v]) {
                Edge &e = adj[pv[v]][pe[v]];

                e.cap -= add;
                adj[v][e.rev].cap += add;
            }

            flow += add;
            cost += add * pathCost;
        }

        return cost;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, p, d, m;
    cin >> n >> p >> d >> m;

    vector<int> a(n), b(n), c(n);

    for (int &x : a)
        cin >> x;

    for (int &x : b)
        cin >> x;

    for (int &x : c)
        cin >> x;

    int s = 0;
    int poem = n + 1;
    int dance = n + 2;
    int music = n + 3;
    int t = n + 4;

    MinCostFlow mf(n + 5);

    for (int i = 0; i < n; ++i) {
        int person = i + 1;

        mf.addEdge(s, person, 1, 0);

        mf.addEdge(person, poem, 1, 1000 - a[i]);
        mf.addEdge(person, dance, 1, 1000 - b[i]);
        mf.addEdge(person, music, 1, 1000 - c[i]);
    }

    mf.addEdge(poem, t, p, 0);
    mf.addEdge(dance, t, d, 0);
    mf.addEdge(music, t, m, 0);

    int k = p + d + m;
    int cost = mf.solve(s, t, k);

    cout << 1LL * 1000 * k - cost << '\n';

    return 0;
}