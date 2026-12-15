#include <bits/stdc++.h>

using namespace std;

struct PersistentSegmentTree {
    vector<int> leftChild, rightChild;
    vector<long long> sum;
    int size;

    PersistentSegmentTree(int n, int reserveNodes) : size(n) {
        leftChild.reserve(reserveNodes);
        rightChild.reserve(reserveNodes);
        sum.reserve(reserveNodes);

        leftChild.push_back(0);
        rightChild.push_back(0);
        sum.push_back(0);
    }

    int update(int prev, int l, int r, int pos, long long value) {
        int cur = leftChild.size();

        leftChild.push_back(leftChild[prev]);
        rightChild.push_back(rightChild[prev]);
        sum.push_back(sum[prev] + value);

        if (l == r)
            return cur;

        int mid = (l + r) / 2;

        if (pos <= mid)
            leftChild[cur] = update(leftChild[prev], l, mid, pos, value);
        else
            rightChild[cur] = update(rightChild[prev], mid + 1, r, pos, value);

        return cur;
    }

    long long query(int node, int l, int r, int ql, int qr) const {
        if (node == 0 || qr < l || r < ql)
            return 0;

        if (ql <= l && r <= qr)
            return sum[node];

        int mid = (l + r) / 2;

        return query(leftChild[node], l, mid, ql, qr) +
               query(rightChild[node], mid + 1, r, ql, qr);
    }

    long long query(int root, int l, int r) const {
        if (size == 0)
            return 0;

        return query(root, 0, size - 1, l, r);
    }
};

struct AhoCorasick {
    vector<int> headEdge;
    vector<int> fail;
    vector<int> segmentRoot;

    vector<int> edgeTo;
    vector<int> edgeNext;
    vector<unsigned char> edgeChar;

    vector<int> terminalHead;
    vector<int> terminalNext;

    AhoCorasick(int maxNodes, int geneCount) {
        headEdge.reserve(maxNodes);
        fail.reserve(maxNodes);
        segmentRoot.reserve(maxNodes);
        terminalHead.reserve(maxNodes);

        terminalNext.resize(geneCount);

        addNode();
    }

    int addNode() {
        int id = headEdge.size();

        headEdge.push_back(-1);
        fail.push_back(0);
        segmentRoot.push_back(0);
        terminalHead.push_back(-1);

        return id;
    }

    int getChild(int node, unsigned char c) const {
        for (int e = headEdge[node]; e != -1; e = edgeNext[e]) {
            if (edgeChar[e] == c)
                return edgeTo[e];
        }

        return -1;
    }

    int addChild(int node, unsigned char c) {
        int child = getChild(node, c);

        if (child != -1)
            return child;

        child = addNode();

        edgeTo.push_back(child);
        edgeNext.push_back(headEdge[node]);
        edgeChar.push_back(c);

        headEdge[node] = edgeTo.size() - 1;

        return child;
    }

    void insert(const string &s, int id) {
        int node = 0;

        for (unsigned char c : s)
            node = addChild(node, c);

        terminalNext[id] = terminalHead[node];
        terminalHead[node] = id;
    }

    void buildFailures() {
        queue<int> q;

        for (int e = headEdge[0]; e != -1; e = edgeNext[e]) {
            int v = edgeTo[e];
            fail[v] = 0;
            q.push(v);
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int e = headEdge[u]; e != -1; e = edgeNext[e]) {
                int v = edgeTo[e];
                unsigned char c = edgeChar[e];

                int f = fail[u];
                int next = getChild(f, c);

                while (next == -1 && f != 0) {
                    f = fail[f];
                    next = getChild(f, c);
                }

                if (next != -1)
                    fail[v] = next;
                else
                    fail[v] = 0;

                q.push(v);
            }
        }
    }

    int move(int state, unsigned char c) const {
        int next = getChild(state, c);

        while (next == -1 && state != 0) {
            state = fail[state];
            next = getChild(state, c);
        }

        return next == -1 ? 0 : next;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> genes(n);
    long long totalGeneLength = 1;

    for (string &gene : genes) {
        cin >> gene;
        totalGeneLength += gene.size();
    }

    vector<int> health(n);

    for (int &x : health)
        cin >> x;

    AhoCorasick ac((int)totalGeneLength, n);

    for (int i = 0; i < n; i++)
        ac.insert(genes[i], i);

    ac.buildFailures();

    PersistentSegmentTree pst(
        n,
        max(1, n * 20 + 5)
    );

    vector<int> order;
    order.reserve(ac.headEdge.size());

    queue<int> q;
    q.push(0);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        order.push_back(u);

        for (int e = ac.headEdge[u]; e != -1; e = ac.edgeNext[e])
            q.push(ac.edgeTo[e]);
    }

    for (int u : order) {
        ac.segmentRoot[u] = ac.segmentRoot[ac.fail[u]];

        for (int id = ac.terminalHead[u];
             id != -1;
             id = ac.terminalNext[id]) {

            ac.segmentRoot[u] =
                pst.update(
                    ac.segmentRoot[u],
                    0,
                    n - 1,
                    id,
                    health[id]
                );
        }
    }

    int s;
    cin >> s;

    long long minHealth = LLONG_MAX;
    long long maxHealth = LLONG_MIN;

    while (s--) {
        int first, last;
        string dna;

        cin >> first >> last >> dna;

        long long total = 0;
        int state = 0;

        for (unsigned char c : dna) {
            state = ac.move(state, c);

            total += pst.query(
                ac.segmentRoot[state],
                first,
                last
            );
        }

        minHealth = min(minHealth, total);
        maxHealth = max(maxHealth, total);
    }

    cout << minHealth << ' ' << maxHealth << '\n';

    return 0;
}
