#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

void runFirst() {
    int t;
    cin >> t;

    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        vector<int> left_nodes;
        vector<int> right_nodes;
        left_nodes.push_back(1);

        for (int i = 2; i <= n; ++i) {
            if (s[i - 2] == '0') {
                left_nodes.push_back(i);
            } else {
                right_nodes.push_back(i);
            }
        }

        if (right_nodes.empty()) {
            // s consists purely of '0's: output a connected non-bipartite graph (triangle + star)
            cout << n << '\n';
            cout << 1 << ' ' << 2 << '\n';
            cout << 2 << ' ' << 3 << '\n';
            cout << 1 << ' ' << 3 << '\n';
            for (int i = 4; i <= n; ++i) {
                cout << 1 << ' ' << i << '\n';
            }
        } else {
            // Output a connected bipartite spanning tree respecting (left_nodes, right_nodes)
            int r0 = right_nodes[0];
            cout << (n - 1) << '\n';
            for (int r : right_nodes) {
                cout << 1 << ' ' << r << '\n';
            }
            for (size_t idx = 1; idx < left_nodes.size(); ++idx) {
                cout << r0 << ' ' << left_nodes[idx] << '\n';
            }
        }
    }
}

void runSecond() {
    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < m; ++i) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> color(n + 1, -1);
        queue<int> q;
        color[1] = 0;
        q.push(1);

        bool is_bipartite = true;
        while (!q.empty() && is_bipartite) {
            int u = q.front();
            q.pop();

            for (int v : adj[u]) {
                if (color[v] == -1) {
                    color[v] = color[u] ^ 1;
                    q.push(v);
                } else if (color[v] == color[u]) {
                    is_bipartite = false;
                    break;
                }
            }
        }

        if (!is_bipartite) {
            cout << string(n - 1, '0') << '\n';
        } else {
            string s(n - 1, '0');
            for (int i = 2; i <= n; ++i) {
                s[i - 2] = static_cast<char>('0' + color[i]);
            }
            cout << s << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string mode;
    if (!(cin >> mode)) {
        return 0;
    }

    if (mode == "first") {
        runFirst();
    } else {
        runSecond();
    }

    return 0;
}
