#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

class HopcroftKarp {
private:
    int n;
    vector<vector<int> > adj;
    vector<int> pairU, pairV, dist;
    const int INF = 1000000000;

    bool bfs() {
        queue<int> q;

        for (int u = 0; u < n; ++u) {
            if (pairU[u] == -1) {
                dist[u] = 0;
                q.push(u);
            } else {
                dist[u] = INF;
            }
        }

        dist[n] = INF;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            if (dist[u] >= dist[n]) {
                continue;
            }

            for (int v : adj[u]) {
                int nextU = pairV[v];

                if (dist[nextU] == INF) {
                    dist[nextU] = dist[u] + 1;

                    if (nextU != n) {
                        q.push(nextU);
                    }
                }
            }
        }

        return dist[n] != INF;
    }

    bool dfs(int u) {
        if (u == n) {
            return true;
        }

        for (int v : adj[u]) {
            int nextU = pairV[v];

            if (dist[nextU] == dist[u] + 1 && dfs(nextU)) {
                pairU[u] = v;
                pairV[v] = u;
                return true;
            }
        }

        dist[u] = INF;
        return false;
    }

public:
    explicit HopcroftKarp(int size)
        : n(size),
          adj(size),
          pairU(size, -1),
          pairV(size + 1, size),
          dist(size + 1, INF) {
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }

    int maximumMatching() {
        int matching = 0;

        while (bfs()) {
            for (int u = 0; u < n; ++u) {
                if (pairU[u] == -1 && dfs(u)) {
                    ++matching;
                }
            }
        }

        return matching;
    }
};

int problemSolving(int k, vector<int> v) {
    int n = static_cast<int>(v.size());

    HopcroftKarp matcher(n);

    // An edge i -> j means both problems can be solved
    // consecutively on the same day.
    // Problem j must be harder than problem i.
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int difference = abs(v[i] - v[j]);

            if (difference >= k) {
                matcher.addEdge(i, j);
            }
        }
    }

    int matching = matcher.maximumMatching();

    // Minimum path cover in a DAG = N - maximum matching.
    return n - matching;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--) {
        int n, k;
        cin >> n >> k;

        vector<int> v(n);

        for (int i = 0; i < n; ++i) {
            cin >> v[i];
        }

        cout << problemSolving(k, v) << '\n';
    }

    return 0;
}
