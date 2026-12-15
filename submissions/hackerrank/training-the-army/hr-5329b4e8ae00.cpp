#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

using ll = long long;

class Dinic {
private:
    struct Edge {
        int to, rev;
        ll cap;
    };

    vector<vector<Edge>> graph;
    vector<int> level, ptr;

    bool bfs(int source, int sink) {
        fill(level.begin(), level.end(), -1);

        queue<int> q;
        q.push(source);
        level[source] = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (const Edge& e : graph[u]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }

        return level[sink] != -1;
    }

    ll dfs(int u, int sink, ll pushed) {
        if (pushed == 0) {
            return 0;
        }

        if (u == sink) {
            return pushed;
        }

        for (int& i = ptr[u]; i < (int)graph[u].size(); ++i) {
            Edge& e = graph[u][i];

            if (e.cap <= 0 || level[e.to] != level[u] + 1) {
                continue;
            }

            ll flow = dfs(e.to, sink, min(pushed, e.cap));

            if (flow == 0) {
                continue;
            }

            e.cap -= flow;
            graph[e.to][e.rev].cap += flow;

            return flow;
        }

        return 0;
    }

public:
    explicit Dinic(int n) {
        graph.resize(n);
        level.resize(n);
        ptr.resize(n);
    }

    void addEdge(int u, int v, ll capacity) {
        Edge forward = {v, (int)graph[v].size(), capacity};
        Edge reverse = {u, (int)graph[u].size(), 0};

        graph[u].push_back(forward);
        graph[v].push_back(reverse);
    }

    ll maxFlow(int source, int sink) {
        ll result = 0;

        while (bfs(source, sink)) {
            fill(ptr.begin(), ptr.end(), 0);

            while (true) {
                ll pushed = dfs(source, sink, (1LL << 60));

                if (pushed == 0) {
                    break;
                }

                result += pushed;
            }
        }

        return result;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<ll> people(n);

    for (int i = 0; i < n; ++i) {
        cin >> people[i];
    }

    int source = n + m;
    int sink = source + 1;

    Dinic dinic(n + m + 2);

    for (int i = 0; i < n; ++i) {
        dinic.addEdge(source, i, people[i]);

        // Every skill type can contribute one occupied slot.
        dinic.addEdge(i, sink, 1);
    }

    for (int i = 0; i < m; ++i) {
        int wizard = n + i;

        int a;
        cin >> a;

        for (int j = 0; j < a; ++j) {
            int skill;
            cin >> skill;
            --skill;

            dinic.addEdge(skill, wizard, 1);
        }

        int b;
        cin >> b;

        for (int j = 0; j < b; ++j) {
            int skill;
            cin >> skill;
            --skill;

            dinic.addEdge(wizard, skill, 1);
        }
    }

    cout << dinic.maxFlow(source, sink) << '\n';

    return 0;
}
