
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;
using ll = long long;

vector<int> bfs(int start, const vector<vector<int>>& adj) {
    int n = (int)adj.size();

    vector<int> dist(n, -1);
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return dist;
}

int farthestNode(const vector<int>& dist) {
    int best = 0;

    for (int i = 1; i < (int)dist.size(); ++i) {
        if (dist[i] > dist[best]) {
            best = i;
        }
    }

    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;

        --u;
        --v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // First BFS: find one endpoint of the diameter.
    vector<int> initialDist = bfs(0, adj);
    int endpointA = farthestNode(initialDist);

    // Second BFS: distances from endpoint A and find B.
    vector<int> distA = bfs(endpointA, adj);
    int endpointB = farthestNode(distA);

    // Diameter of the tree.
    ll diameter = distA[endpointB];

    // Third BFS: distances from endpoint B.
    vector<int> distB = bfs(endpointB, adj);

    // Answer each journey in O(1).
    while (m--) {
        int v;
        ll k;
        cin >> v >> k;

        --v;

        ll eccentricity = max(distA[v], distB[v]);
        ll answer = eccentricity + (k - 1) * diameter;

        cout << answer << '\n';
    }

    return 0;
}
