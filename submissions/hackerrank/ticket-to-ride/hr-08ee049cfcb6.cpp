#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class SegmentTree {
    int n;
    const long long NEG = -(1LL << 60);
    vector<long long> mx;
    vector<long long> lazy;

    void build(int p, int l, int r, const vector<long long>& a) {
        if (r - l == 1) {
            mx[p] = (l < (int)a.size()) ? a[l] : NEG;
            return;
        }

        int mid = (l + r) >> 1;

        build(p << 1, l, mid, a);
        build(p << 1 | 1, mid, r, a);

        mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
    }

    void apply(int p, long long x) {
        mx[p] += x;
        lazy[p] += x;
    }

    void push(int p) {
        if (lazy[p] == 0)
            return;

        apply(p << 1, lazy[p]);
        apply(p << 1 | 1, lazy[p]);
        lazy[p] = 0;
    }

    void rangeAdd(int p, int l, int r, int ql, int qr, long long x) {
        if (qr <= l || r <= ql)
            return;

        if (ql <= l && r <= qr) {
            apply(p, x);
            return;
        }

        push(p);

        int mid = (l + r) >> 1;

        rangeAdd(p << 1, l, mid, ql, qr, x);
        rangeAdd(p << 1 | 1, mid, r, ql, qr, x);

        mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
    }

public:
    SegmentTree(const vector<long long>& a) {
        n = 1;

        while (n < (int)a.size())
            n <<= 1;

        mx.assign(2 * n, NEG);
        lazy.assign(2 * n, 0);

        build(1, 0, n, a);
    }

    void rangeAdd(int l, int r, long long x) {
        rangeAdd(1, 0, n, l, r, x);
    }

    void allAdd(long long x) {
        apply(1, x);
    }

    long long getMax() const {
        return mx[1];
    }
};

struct Edge {
    int to;
    long long weight;
};

struct DFSFrame {
    int u;
    int parent;
    long long distance;
    int nextEdge;
    bool entered;
};

struct CalcFrame {
    int u;
    int parent;
    long long parentWeight;
    int nextEdge;
    bool entered;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<Edge>> graph(n);
    vector<vector<Edge>> tickets(n);
    vector<vector<Edge>> other(n);
    vector<vector<Edge>> down(n);
    vector<vector<Edge>> up(n);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        long long w;

        cin >> u >> v >> w;

        --u;
        --v;

        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    int m;
    cin >> m;

    for (int i = 0; i < m; i++) {
        int u, v;
        long long cost;

        cin >> u >> v >> cost;

        --u;
        --v;

        tickets[u].push_back({v, cost});
        tickets[v].push_back({u, cost});
    }

    vector<int> tin(n), tout(n), depth(n);
    vector<long long> dist(n);
    vector<long long> ancestorTicketSum(n, 0);

    vector<int> path(n + 1);
    vector<int> state(n, 0);

    int timer = 0;

    vector<DFSFrame> dfsStack;
    dfsStack.push_back({0, -1, 0, 0, false});

    while (!dfsStack.empty()) {
        DFSFrame &frame = dfsStack.back();
        int u = frame.u;

        if (!frame.entered) {
            state[u] = 1;

            depth[u] = (frame.parent == -1)
                     ? 0
                     : depth[frame.parent] + 1;

            dist[u] = frame.distance;
            path[depth[u]] = u;

            tin[u] = timer++;
            frame.entered = true;

            for (const Edge &ticket : tickets[u]) {
                int v = ticket.to;
                long long cost = ticket.weight;

                if (state[v] == 0)
                    continue;

                if (state[v] == 1) {
                    int child = path[depth[v] + 1];

                    down[child].push_back({u, cost});
                    up[u].push_back({child, cost});

                    ancestorTicketSum[u] += cost;
                } else {
                    other[u].push_back({v, cost});
                    other[v].push_back({u, cost});
                }
            }
        }

        if (frame.nextEdge < (int)graph[u].size()) {
            Edge e = graph[u][frame.nextEdge++];

            if (e.to == frame.parent)
                continue;

            dfsStack.push_back({
                e.to,
                u,
                frame.distance + e.weight,
                0,
                false
            });
        } else {
            tout[u] = timer;
            state[u] = 2;
            dfsStack.pop_back();
        }
    }

    vector<long long> initial(n);

    for (int u = 0; u < n; u++)
        initial[tin[u]] = -dist[u];

    SegmentTree seg(initial);

    for (int u = 0; u < n; u++) {
        if (ancestorTicketSum[u] != 0)
            seg.rangeAdd(
                tin[u],
                tout[u],
                ancestorTicketSum[u]
            );
    }

    auto addSubtree = [&](int u, long long value) {
        seg.rangeAdd(tin[u], tout[u], value);
    };

    long long answer = 0;

    vector<CalcFrame> calcStack;
    calcStack.push_back({0, -1, 0, 0, false});

    while (!calcStack.empty()) {
        CalcFrame &frame = calcStack.back();
        int u = frame.u;

        if (!frame.entered) {
            for (const Edge &e : other[u])
                addSubtree(e.to, e.weight);

            for (const Edge &e : down[u])
                addSubtree(e.to, -e.weight);

            for (const Edge &e : up[u]) {
                seg.allAdd(e.weight);
                addSubtree(e.to, -e.weight);
            }

            answer = max(answer, seg.getMax());

            frame.entered = true;
        }

        bool moved = false;

        while (frame.nextEdge < (int)graph[u].size()) {
            Edge e = graph[u][frame.nextEdge++];

            if (e.to == frame.parent)
                continue;

            seg.allAdd(-e.weight);
            addSubtree(e.to, 2 * e.weight);

            calcStack.push_back({
                e.to,
                u,
                e.weight,
                0,
                false
            });

            moved = true;
            break;
        }

        if (moved)
            continue;

        for (const Edge &e : other[u])
            addSubtree(e.to, -e.weight);

        for (const Edge &e : down[u])
            addSubtree(e.to, e.weight);

        for (const Edge &e : up[u]) {
            seg.allAdd(-e.weight);
            addSubtree(e.to, e.weight);
        }

        if (frame.parent != -1) {
            seg.allAdd(frame.parentWeight);
            addSubtree(u, -2 * frame.parentWeight);
        }

        calcStack.pop_back();
    }

    cout << answer << '\n';

    return 0;
}
