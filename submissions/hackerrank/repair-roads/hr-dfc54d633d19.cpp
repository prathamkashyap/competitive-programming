#include <iostream>
#include <vector>

using namespace std;

enum State {
    COOL = 0,
    NORMAL = 1,
    LAME = 2
};

int dfs(int u, int parent, const vector<vector<int>>& graph, int& state) {
    int coolChildren = 0;
    int lameChildren = 0;
    int sum = 0;

    for (int v : graph[u]) {
        if (v == parent) {
            continue;
        }

        int childState = COOL;
        sum += dfs(v, u, graph, childState);

        if (childState == COOL) {
            ++coolChildren;
        }

        if (childState == LAME) {
            ++lameChildren;
        }
    }

    int v0, v1, v2;

    if (coolChildren % 2 == 1) {
        v0 = sum - coolChildren / 2;
    } else {
        v0 = sum - coolChildren / 2 + 1;
    }

    if (coolChildren > 0) {
        v1 = sum - coolChildren / 2;
    } else {
        v1 = sum + 1;
    }

    if (coolChildren > 0) {
        v2 = sum - coolChildren / 2;
    } else if (lameChildren == 0) {
        v2 = sum;
    } else {
        v2 = sum + 1;
    }

    if (v0 == v1 && v1 == v2) {
        state = COOL;
    } else if (v0 == v1) {
        state = LAME;
    } else {
        state = NORMAL;
    }

    return v2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<vector<int>> graph(n);

        for (int i = 0; i < n - 1; ++i) {
            int u, v;
            cin >> u >> v;

            graph[u].push_back(v);
            graph[v].push_back(u);
        }

        int rootState = COOL;
        cout << dfs(0, -1, graph, rootState) << '\n';
    }

    return 0;
}
