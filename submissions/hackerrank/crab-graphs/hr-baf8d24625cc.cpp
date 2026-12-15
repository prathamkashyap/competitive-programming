#include <bits/stdc++.h>
using namespace std;

class Dinic {
    struct Edge {
        int to, rev, cap;
    };

    vector<vector<Edge>> adj;
    vector<int> level, ptr;

    bool bfs(int source, int sink) {
        fill(level.begin(), level.end(), -1);

        queue<int> q;
        q.push(source);
        level[source] = 0;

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

        return level[sink] != -1;
    }

    int dfs(int u, int sink, int pushed) {
        if (pushed == 0) {
            return 0;
        }

        if (u == sink) {
            return pushed;
        }

        for (int& i = ptr[u]; i < (int)adj[u].size(); i++) {
            Edge& e = adj[u][i];

            if (e.cap == 0 || level[e.to] != level[u] + 1) {
                continue;
            }

            int flow = dfs(e.to, sink, min(pushed, e.cap));

            if (flow == 0) {
                continue;
            }

            e.cap -= flow;
            adj[e.to][e.rev].cap += flow;

            return flow;
        }

        return 0;
    }

public:
    Dinic(int n) {
        adj.resize(n);
        level.resize(n);
        ptr.resize(n);
    }

    void addEdge(int u, int v, int cap) {
        Edge a = {v, (int)adj[v].size(), cap};
        Edge b = {u, (int)adj[u].size(), 0};

        adj[u].push_back(a);
        adj[v].push_back(b);
    }

    int maxFlow(int source, int sink) {
        int flow = 0;

        while (bfs(source, sink)) {
            fill(ptr.begin(), ptr.end(), 0);

            while (int pushed = dfs(source, sink, INT_MAX)) {
                flow += pushed;
            }
        }

        return flow;
    }
};

int crabGraphs(int n, int t, vector<vector<int>> graph) {
    int source = 0;
    int sink = 2 * n + 1;

    Dinic dinic(2 * n + 2);

    vector<int> degree(n + 1, 0);

    for (auto& edge : graph) {
        int u = edge[0];
        int v = edge[1];

        degree[u]++;
        degree[v]++;

        dinic.addEdge(u, n + v, 1);
        dinic.addEdge(v, n + u, 1);
    }

    for (int i = 1; i <= n; i++) {
        dinic.addEdge(source, i, min(t, degree[i]));
        dinic.addEdge(n + i, sink, 1);
    }

    return dinic.maxFlow(source, sink);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int c;
    cin >> c;

    while (c--) {
        int n, t, m;
        cin >> n >> t >> m;

        vector<vector<int>> graph(m, vector<int>(2));

        for (int i = 0; i < m; i++) {
            cin >> graph[i][0] >> graph[i][1];
        }

        cout << crabGraphs(n, t, graph) << '\n';
    }

    return 0;
}
