#include <bits/stdc++.h>
using namespace std;

using PII = pair<int, int>;

const int MAX_SERVERS = 100005;
const int MAX_EDGES = 500005;

// At most 2 nodes are created per initial edge,
// and at most 2 more per successful reassignment.
const int MAX_NODES = 2000005;

struct Edge : PII {
    int admin;
    int len;

    Edge(int u = 0, int v = 0, int a = 0, int l = 0)
        : PII(u, v), admin(a), len(l) {}
};

Edge edges[MAX_EDGES];

struct Node {
    Node *fa;
    Node *ch[2];

    // Sum of edge lengths represented in the splay subtree.
    int sum;

    // arc[0] is the edge connecting to the left child.
    // arc[1] is the edge connecting to the right child.
    int arc[2];

    bool rev;

    void init() {
        fa = nullptr;
        ch[0] = ch[1] = nullptr;
        sum = 0;
        arc[0] = arc[1] = 0;
        rev = false;
    }

    int getSum() const {
        return sum;
    }

    int getArc(int side) const {
        return ch[side] ? edges[arc[side]].len : 0;
    }

    void markReverse() {
        rev ^= 1;
        swap(ch[0], ch[1]);
        swap(arc[0], arc[1]);
    }

    void pushDown() {
        if (!rev)
            return;

        rev = false;

        if (ch[0])
            ch[0]->markReverse();

        if (ch[1])
            ch[1]->markReverse();
    }

    void update() {
        sum =
            (ch[0] ? ch[0]->sum : 0) +
            getArc(0) +
            (ch[1] ? ch[1]->sum : 0) +
            getArc(1);
    }

    void rotate(int c) {
        Node *y = fa;

        y->ch[1 - c] = ch[c];

        if (ch[c])
            ch[c]->fa = y;

        fa = y->fa;

        if (y->fa) {
            if (y->fa->ch[0] == y)
                y->fa->ch[0] = this;
            else
                y->fa->ch[1] = this;
        }

        ch[c] = y;
        y->fa = this;

        y->update();
    }

    void splay(Node *stop) {
        pushDown();

        while (fa != stop) {
            if (fa->fa == stop) {
                fa->pushDown();
                pushDown();

                if (fa->ch[0] == this)
                    rotate(1);
                else
                    rotate(0);
            }
            else {
                Node *y = fa;
                Node *z = y->fa;

                z->pushDown();
                y->pushDown();
                pushDown();

                if (z->ch[0] == y) {
                    if (y->ch[0] == this) {
                        y->rotate(1);
                        rotate(1);
                    }
                    else {
                        rotate(0);
                        rotate(1);
                    }
                }
                else {
                    if (y->ch[1] == this) {
                        y->rotate(0);
                        rotate(0);
                    }
                    else {
                        rotate(1);
                        rotate(0);
                    }
                }
            }
        }

        update();
    }
};

Node nodePool[MAX_NODES];
Node *ptr = nodePool;

struct Administrator {
    // Degree is at most 2, so uint8_t is enough.
    unsigned char degree[MAX_SERVERS]{};

    // One vertex-node per (administrator, server).
    Node *mem[MAX_SERVERS]{};

    Node* node(int v) {
        if (mem[v])
            return mem[v];

        Node *p = ptr++;
        p->init();

        mem[v] = p;
        return p;
    }

    bool link(int v, int u, int edgeId) {
        Node *a = node(v);
        Node *b = node(u);

        a->splay(nullptr);
        b->splay(nullptr);

        // Already connected in this administrator's forest.
        if (a->fa != nullptr || b->fa != nullptr)
            return false;

        if (a->ch[1]) {
            a->markReverse();
            a->pushDown();
        }

        if (b->ch[0]) {
            b->markReverse();
            b->pushDown();
        }

        a->ch[1] = b;
        a->arc[1] = edgeId;

        b->fa = a;
        b->arc[0] = edgeId;

        a->update();

        ++degree[v];
        ++degree[u];

        return true;
    }

    void cut(int v, int u) {
        Node *a = node(v);
        Node *b = node(u);

        a->splay(nullptr);
        b->splay(a);

        if (a->ch[0] == b)
            a->ch[0] = nullptr;
        else
            a->ch[1] = nullptr;

        a->update();

        b->fa = nullptr;

        --degree[v];
        --degree[u];
    }

    int query(int v, int u) {
        if (v == u)
            return -1;

        Node *a = node(v);
        Node *b = node(u);

        b->splay(nullptr);
        a->splay(nullptr);

        if (a->fa == nullptr && b->fa == nullptr)
            return -1;

        b->splay(a);

        if (a->ch[0] == b) {
            return a->getArc(0)
                 + (b->ch[1] ? b->ch[1]->getSum() : 0)
                 + b->getArc(1);
        }
        else {
            return b->getArc(0)
                 + (b->ch[0] ? b->ch[0]->getSum() : 0)
                 + a->getArc(1);
        }
    }

    void modify(int v, int u) {
        node(v)->splay(nullptr);
        node(u)->splay(nullptr);
    }
};

Administrator admin[101];

int findEdge(int L, int u, int v) {
    if (u > v)
        swap(u, v);

    int lo = 0;
    int hi = L;

    while (lo < hi) {
        int mid = (lo + hi) / 2;

        if (edges[mid].first < u ||
            (edges[mid].first == u &&
             edges[mid].second < v)) {
            lo = mid + 1;
        }
        else {
            hi = mid;
        }
    }

    if (lo < L &&
        edges[lo].first == u &&
        edges[lo].second == v) {
        return lo;
    }

    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int S, L, A, T;
    cin >> S >> L >> A >> T;

    for (int i = 0; i < L; i++) {
        int u, v, a;
        cin >> u >> v >> a;

        if (u > v)
            swap(u, v);

        edges[i] = Edge(u, v, a, 0);
    }

    sort(
        edges,
        edges + L,
        [](const Edge &x, const Edge &y) {
            if (x.first != y.first)
                return x.first < y.first;

            return x.second < y.second;
        }
    );

    // Build initial forests.
    for (int i = 0; i < L; i++) {
        admin[edges[i].admin].link(
            edges[i].first,
            edges[i].second,
            i
        );
    }

    while (T--) {
        int type;
        cin >> type;

        if (type == 1) {
            int u, v, newAdmin;
            cin >> u >> v >> newAdmin;

            int id = findEdge(L, u, v);

            if (id == -1) {
                cout << "Wrong link\n";
                continue;
            }

            if (edges[id].admin == newAdmin) {
                cout << "Already controlled link\n";
                continue;
            }

            if (admin[newAdmin].degree[u] == 2 ||
                admin[newAdmin].degree[v] == 2) {
                cout << "Server overload\n";
                continue;
            }

            /*
                Try inserting into the new administrator first.
                If this creates a cycle, link() returns false and
                nothing has been modified.
            */
            if (!admin[newAdmin].link(u, v, id)) {
                cout << "Network redundancy\n";
                continue;
            }

            int oldAdmin = edges[id].admin;

            admin[oldAdmin].cut(u, v);

            edges[id].admin = newAdmin;

            cout << "Assignment done\n";
        }
        else if (type == 2) {
            int u, v, devices;
            cin >> u >> v >> devices;

            int id = findEdge(L, u, v);

            edges[id].len = devices;

            admin[edges[id].admin].modify(u, v);
        }
        else {
            int u, v, a;
            cin >> u >> v >> a;

            int result = admin[a].query(u, v);

            if (result == -1)
                cout << "No connection\n";
            else
                cout << result
                     << " security devices placed\n";
        }
    }

    return 0;
}
