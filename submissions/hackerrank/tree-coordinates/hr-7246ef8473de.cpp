#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>
#include <utility>

using namespace std;

struct Best {
    int value;
    int color;
};

class Solver {
    int n;
    int LOG;

    vector<vector<int>> g;
    vector<char> removed;

    vector<int> parentTemp;
    vector<int> sub;
    vector<int> centroidLevel;
    vector<int> childBranch;

    vector<vector<int>> children;

    vector<vector<int>> ancestor;
    vector<vector<int>> branch;
    vector<vector<int>> dist;

    vector<vector<Best>> best1;
    vector<vector<Best>> best2;

    vector<int> reqA;
    vector<int> reqB;

    int answer = 0;
    const int NEG = -1000000000;

    int findCentroid(int start) {
        vector<int> nodes;
        vector<int> st;

        st.push_back(start);
        parentTemp[start] = -1;

        while (!st.empty()) {
            int u = st.back();
            st.pop_back();

            nodes.push_back(u);

            for (int v : g[u]) {
                if (removed[v] || v == parentTemp[u])
                    continue;

                parentTemp[v] = u;
                st.push_back(v);
            }
        }

        for (int u : nodes)
            sub[u] = 1;

        for (int i = (int)nodes.size() - 1; i >= 0; --i) {
            int u = nodes[i];

            if (parentTemp[u] != -1)
                sub[parentTemp[u]] += sub[u];
        }

        int total = (int)nodes.size();

        for (int u : nodes) {
            int largest = total - sub[u];

            for (int v : g[u]) {
                if (!removed[v] && parentTemp[v] == u)
                    largest = max(largest, sub[v]);
            }

            if (largest * 2 <= total)
                return u;
        }

        return start;
    }

    void fillLayer(int level, int centroid, int start, int colorId) {
        vector<tuple<int, int, int>> st;
        st.push_back({start, centroid, 1});

        while (!st.empty()) {
            auto [u, p, d] = st.back();
            st.pop_back();

            ancestor[level][u] = centroid;
            branch[level][u] = colorId;
            dist[level][u] = d;

            for (int v : g[u]) {
                if (removed[v] || v == p)
                    continue;

                st.push_back({v, u, d + 1});
            }
        }
    }

    int build(int start, int level) {
        int c = findCentroid(start);

        centroidLevel[c] = level;
        ancestor[level][c] = c;
        branch[level][c] = -1;
        dist[level][c] = 0;

        removed[c] = true;

        int colorId = 0;

        for (int v : g[c]) {
            if (removed[v])
                continue;

            fillLayer(level, c, v, colorId);

            int child = build(v, level + 1);

            children[c].push_back(child);
            childBranch[child] = colorId;

            ++colorId;
        }

        return c;
    }

    void updateBest(Best &a, Best &b, int value, int color) {
        if (a.value < value) {
            if (a.color != color)
                b = a;

            a = {value, color};
        }
        else if (b.value < value && color != a.color) {
            b = {value, color};
        }
    }

    void updatePoint(int v, int value) {
        for (int level = 0; level <= centroidLevel[v]; ++level) {
            int c = ancestor[level][v];

            updateBest(
                best1[level][c],
                best2[level][c],
                value + dist[level][v],
                branch[level][v]
            );
        }
    }

    int getValue(int v) {
        int result = NEG;

        for (int level = 0; level <= centroidLevel[v]; ++level) {
            int c = ancestor[level][v];
            int color = branch[level][v];

            if (best1[level][c].color != color ||
                best1[level][c].color == -1) {
                result = max(
                    result,
                    best1[level][c].value + dist[level][v]
                );
            }
            else if (best2[level][c].color != color ||
                     best2[level][c].color == -1) {
                result = max(
                    result,
                    best2[level][c].value + dist[level][v]
                );
            }
        }

        return result;
    }

    void clearPoint(int v) {
        for (int level = 0; level <= centroidLevel[v]; ++level) {
            int c = ancestor[level][v];

            best1[level][c].value = NEG;
            best2[level][c].value = NEG;
        }
    }

    void process(int centroid, const vector<int> &requests) {
        int level = centroidLevel[centroid];
        int degree = (int)children[centroid].size();

        vector<vector<int>> groups(degree);

        for (int id : requests) {
            if (reqA[id] == centroid) {
                int value = getValue(reqB[id]);

                if (value != NEG)
                    answer = max(answer, value);

                updatePoint(reqB[id], 0);
            }
            else {
                int colorId = branch[level][reqA[id]];
                groups[colorId].push_back(id);
            }
        }

        for (int colorId = 0; colorId < degree; ++colorId) {
            for (int id : groups[colorId]) {
                int value = getValue(reqB[id]);

                if (value != NEG) {
                    answer = max(
                        answer,
                        value + dist[level][reqA[id]]
                    );
                }
            }

            for (int id : groups[colorId])
                updatePoint(
                    reqB[id],
                    dist[level][reqA[id]]
                );
        }

        for (int id : requests)
            clearPoint(reqB[id]);

        for (int child : children[centroid]) {
            int colorId = childBranch[child];

            if (!groups[colorId].empty())
                process(child, groups[colorId]);
        }
    }

public:
    int solve(
        int n_,
        const vector<vector<int>> &edges,
        const vector<vector<int>> &points
    ) {
        n = n_;

        g.assign(n + 1, {});

        for (const auto &e : edges) {
            g[e[0]].push_back(e[1]);
            g[e[1]].push_back(e[0]);
        }

        LOG = 1;
        while ((1 << LOG) <= n)
            ++LOG;

        removed.assign(n + 1, false);
        parentTemp.assign(n + 1, -1);
        sub.assign(n + 1, 0);

        centroidLevel.assign(n + 1, 0);
        childBranch.assign(n + 1, -1);

        children.assign(n + 1, {});

        ancestor.assign(LOG, vector<int>(n + 1, -1));
        branch.assign(LOG, vector<int>(n + 1, -1));
        dist.assign(LOG, vector<int>(n + 1, 0));

        best1.assign(
            LOG,
            vector<Best>(n + 1, {NEG, -2})
        );

        best2.assign(
            LOG,
            vector<Best>(n + 1, {NEG, -2})
        );

        build(1, 0);

        int m = points.size();

        reqA.resize(m);
        reqB.resize(m);

        vector<int> requests(m);

        for (int i = 0; i < m; ++i) {
            reqA[i] = points[i][0];
            reqB[i] = points[i][1];
            requests[i] = i;
        }

        int root = -1;

        for (int i = 1; i <= n; ++i) {
            if (centroidLevel[i] == 0) {
                root = i;
                break;
            }
        }

        if (m >= 2)
            process(root, requests);

        return answer;
    }
};

int treeCoordinates(
    int n,
    vector<vector<int>> edges,
    vector<vector<int>> points
) {
    Solver solver;
    return solver.solve(n, edges, points);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> edges(n - 1, vector<int>(2));

    for (auto &e : edges)
        cin >> e[0] >> e[1];

    vector<vector<int>> points(m, vector<int>(2));

    for (auto &p : points)
        cin >> p[0] >> p[1];

    cout << treeCoordinates(n, edges, points) << '\n';

    return 0;
}
