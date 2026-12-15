#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

/*
 * Complete the 'storyOfATree' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY edges
 *  3. INTEGER k
 *  4. 2D_INTEGER_ARRAY guesses
 */

using ll = long long;

string storyOfATree(int n, vector<vector<int>> edges, int k,
                    vector<vector<int>> guesses) {
    vector<vector<int>> adj(n + 1);

    for (auto& edge : edges) {
        int u = edge[0];
        int v = edge[1];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    auto encode = [](int u, int v) -> ll {
        return (static_cast<ll>(u) << 32) | static_cast<unsigned int>(v);
    };

    unordered_set<ll> guessed;

    for (auto& guess : guesses) {
        guessed.insert(encode(guess[0], guess[1]));
    }

    vector<int> parent(n + 1, 0);
    vector<int> order;

    order.reserve(n);
    order.push_back(1);
    parent[1] = -1;

    int correct = 0;

    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];

        for (int v : adj[u]) {
            if (v == parent[u]) {
                continue;
            }

            parent[v] = u;
            order.push_back(v);

            if (guessed.count(encode(u, v))) {
                correct++;
            }
        }
    }

    vector<int> dp(n + 1, 0);
    dp[1] = correct;

    int winningRoots = 0;

    if (dp[1] >= k) {
        winningRoots++;
    }

    for (int i = 1; i < n; i++) {
        int v = order[i];
        int u = parent[v];

        dp[v] = dp[u];

        if (guessed.count(encode(u, v))) {
            dp[v]--;
        }

        if (guessed.count(encode(v, u))) {
            dp[v]++;
        }

        if (dp[v] >= k) {
            winningRoots++;
        }
    }

    int g = __gcd(winningRoots, n);

    return to_string(winningRoots / g) + "/" + to_string(n / g);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        int n;
        cin >> n;

        vector<vector<int>> edges(n - 1, vector<int>(2));

        for (int i = 0; i < n - 1; i++) {
            cin >> edges[i][0] >> edges[i][1];
        }

        int g, k;
        cin >> g >> k;

        vector<vector<int>> guesses(g, vector<int>(2));

        for (int i = 0; i < g; i++) {
            cin >> guesses[i][0] >> guesses[i][1];
        }

        cout << storyOfATree(n, edges, k, guesses) << '\n';
    }

    return 0;
}
