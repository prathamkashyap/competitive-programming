
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Episode {
    int start[2];
    int finish[2];
};

bool overlaps(const Episode& a, int optionA,
              const Episode& b, int optionB) {
    return max(a.start[optionA], b.start[optionB])
        <= min(a.finish[optionA], b.finish[optionB]);
}

class TwoSAT {
private:
    int n;
    vector<vector<int> > graph, reverseGraph;
    vector<int> visited, order, component;

    void dfs1(int u) {
        visited[u] = 1;

        for (int v : graph[u]) {
            if (!visited[v]) {
                dfs1(v);
            }
        }

        order.push_back(u);
    }

    void dfs2(int u, int id) {
        component[u] = id;

        for (int v : reverseGraph[u]) {
            if (component[v] == -1) {
                dfs2(v, id);
            }
        }
    }

public:
    explicit TwoSAT(int variables)
        : n(variables),
          graph(2 * variables),
          reverseGraph(2 * variables) {}

    void addImplication(int u, int v) {
        graph[u].push_back(v);
        reverseGraph[v].push_back(u);
    }

    // Forbid choosing both options represented by a and b.
    void addConflict(int a, int b) {
        addImplication(a, b ^ 1);
        addImplication(b, a ^ 1);
    }

    bool satisfiable(int left, int right) {
        int total = 2 * n;

        visited.assign(total, 0);
        component.assign(total, -1);
        order.clear();
        order.reserve(total);

        for (int i = 0; i < total; ++i) {
            if (!visited[i]) {
                dfs1(i);
            }
        }

        reverse(order.begin(), order.end());

        int id = 0;

        for (int u : order) {
            if (component[u] == -1) {
                dfs2(u, id++);
            }
        }

        // For each selected episode, its two alternatives
        // must belong to different strongly connected components.
        for (int i = left; i <= right; ++i) {
            if (component[2 * i] == component[2 * i + 1]) {
                return false;
            }
        }

        return true;
    }
};

bool canRecord(int left, int right,
               const vector<Episode>& episodes) {
    int n = (int)episodes.size();
    TwoSAT sat(n);

    for (int i = left; i <= right; ++i) {
        for (int j = i + 1; j <= right; ++j) {
            for (int a = 0; a < 2; ++a) {
                for (int b = 0; b < 2; ++b) {
                    if (overlaps(episodes[i], a,
                                 episodes[j], b)) {
                        int optionA = 2 * i + a;
                        int optionB = 2 * j + b;

                        sat.addConflict(optionA, optionB);
                    }
                }
            }
        }
    }

    return sat.satisfiable(left, right);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<Episode> episodes(n);

        for (int i = 0; i < n; ++i) {
            cin >> episodes[i].start[0]
                >> episodes[i].finish[0]
                >> episodes[i].start[1]
                >> episodes[i].finish[1];
        }

        int right = -1;
        int bestLeft = 0;
        int bestRight = 0;

        for (int left = 0; left < n; ++left) {
            // The previously feasible range remains feasible
            // after removing its leftmost episode.
            while (right + 1 < n &&
                   canRecord(left, right + 1, episodes)) {
                ++right;
            }

            // Prefer the earliest left endpoint when lengths tie.
            if (right - left > bestRight - bestLeft) {
                bestLeft = left;
                bestRight = right;
            }
        }

        cout << bestLeft + 1 << ' '
             << bestRight + 1 << '\n';
    }

    return 0;
}
