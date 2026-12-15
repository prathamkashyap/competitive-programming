
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const long long MOD = 1000000000LL;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> graph(n);
    vector<vector<int>> reverseGraph(n);

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;

        graph[u].push_back(v);
        reverseGraph[v].push_back(u);
    }

    // 1. Find vertices reachable from city 1.
    vector<bool> fromStart(n, false);
    queue<int> q;

    q.push(0);
    fromStart[0] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : graph[u]) {
            if (!fromStart[v]) {
                fromStart[v] = true;
                q.push(v);
            }
        }
    }

    // If city N cannot be reached, no paths exist.
    if (!fromStart[n - 1]) {
        cout << 0 << '\n';
        return 0;
    }

    // 2. Find vertices that can reach city N.
    vector<bool> toEnd(n, false);

    q.push(n - 1);
    toEnd[n - 1] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : reverseGraph[u]) {
            if (!toEnd[v]) {
                toEnd[v] = true;
                q.push(v);
            }
        }
    }

    // A vertex matters only if it is reachable from city 1
    // and can subsequently reach city N.
    vector<bool> useful(n, false);
    int usefulCount = 0;

    for (int i = 0; i < n; ++i) {
        useful[i] = fromStart[i] && toEnd[i];

        if (useful[i]) {
            ++usefulCount;
        }
    }

    // 3. Build indegrees inside the useful subgraph.
    vector<int> indegree(n, 0);

    for (int u = 0; u < n; ++u) {
        if (!useful[u]) continue;

        for (int v : graph[u]) {
            if (useful[v]) {
                ++indegree[v];
            }
        }
    }

    // 4. Topological sort using Kahn's algorithm.
    q = queue<int>();

    for (int i = 0; i < n; ++i) {
        if (useful[i] && indegree[i] == 0) {
            q.push(i);
        }
    }

    vector<int> topo;
    topo.reserve(usefulCount);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        topo.push_back(u);

        for (int v : graph[u]) {
            if (!useful[v]) continue;

            --indegree[v];

            if (indegree[v] == 0) {
                q.push(v);
            }
        }
    }

    // A cycle among useful cities means infinitely many paths.
    if ((int)topo.size() != usefulCount) {
        cout << "INFINITE PATHS\n";
        return 0;
    }

    // 5. Count paths in topological order.
    vector<long long> dp(n, 0);
    dp[0] = 1;

    for (int u : topo) {
        for (int v : graph[u]) {
            if (!useful[v]) continue;

            // Each road is processed separately, including
            // parallel roads between the same two cities.
            dp[v] = (dp[v] + dp[u]) % MOD;
        }
    }

    cout << dp[n - 1] << '\n';

    return 0;
}
