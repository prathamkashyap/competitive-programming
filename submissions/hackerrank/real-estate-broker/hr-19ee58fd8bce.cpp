#include <bits/stdc++.h>

using namespace std;

vector<string> split_string(string);

/*
 * Complete the realEstateBroker function below.
 */

int realEstateBroker(vector<vector<int>> clients, vector<vector<int>> houses) {
    int n = clients.size();
    int m = houses.size();

    vector<vector<int>> adj(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (houses[j][0] > clients[i][0] &&
                houses[j][1] <= clients[i][1]) {
                adj[i].push_back(j);
            }
        }
    }

    vector<int> match(m, -1);
    vector<int> visited(n, 0);

    function<bool(int, int)> dfs = [&](int u, int timer) {
        if (visited[u] == timer) {
            return false;
        }

        visited[u] = timer;

        for (int v : adj[u]) {
            if (match[v] == -1 || dfs(match[v], timer)) {
                match[v] = u;
                return true;
            }
        }

        return false;
    };

    int ans = 0;

    for (int i = 0; i < n; i++) {
        if (dfs(i, i + 1)) {
            ans++;
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> clients(n, vector<int>(2));
    vector<vector<int>> houses(m, vector<int>(2));

    for (int i = 0; i < n; i++) {
        cin >> clients[i][0] >> clients[i][1];
    }

    for (int i = 0; i < m; i++) {
        cin >> houses[i][0] >> houses[i][1];
    }

    cout << realEstateBroker(clients, houses) << '\n';

    return 0;
}
