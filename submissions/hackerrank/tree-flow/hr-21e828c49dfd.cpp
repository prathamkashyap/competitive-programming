#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

struct Edge {
    int to;
    ll weight;
};

struct State {
    int node;
    int parent;
    ll distance;
};

ll sumDistances(int source, const vector<vector<Edge>>& graph) {
    vector<State> st;
    st.reserve(graph.size());
    st.push_back({source, -1, 0});

    ll total = 0;

    while (!st.empty()) {
        State current = st.back();
        st.pop_back();

        total += current.distance;

        for (const Edge& edge : graph[current.node]) {
            if (edge.to == current.parent) {
                continue;
            }

            st.push_back({
                edge.to,
                current.node,
                current.distance + edge.weight
            });
        }
    }

    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<vector<Edge>> graph(N);

    for (int i = 0; i < N - 1; ++i) {
        int u, v;
        ll w;
        cin >> u >> v >> w;

        --u;
        --v;

        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    ll sumFromFirst = sumDistances(0, graph);
    ll sumFromLast = sumDistances(N - 1, graph);

    cout << min(sumFromFirst, sumFromLast) << '\n';

    return 0;
}
