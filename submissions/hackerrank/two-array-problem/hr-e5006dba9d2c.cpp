#include <bits/stdc++.h>
using namespace std;

struct Point {
    long double x, y;
};

struct Circle {
    Point c;
    long double r;
};

static mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());

static long double dist2(const Point& a, const Point& b) {
    long double dx = a.x - b.x;
    long double dy = a.y - b.y;
    return dx * dx + dy * dy;
}

static bool inside(const Circle& c, const Point& p) {
    long double d = dist2(c.c, p);
    long double rr = c.r * c.r;
    return d <= rr + 1e-18L;
}

static Circle circle2(const Point& a, const Point& b) {
    Point c{
        (a.x + b.x) / 2.0L,
        (a.y + b.y) / 2.0L
    };

    return {c, sqrtl(dist2(a, b)) / 2.0L};
}

static Circle circle3(const Point& a, const Point& b, const Point& c) {
    long double ax = a.x, ay = a.y;
    long double bx = b.x, by = b.y;
    long double cx = c.x, cy = c.y;

    long double d = 2.0L * (
        ax * (by - cy) +
        bx * (cy - ay) +
        cx * (ay - by)
    );

    if (fabsl(d) < 1e-18L) {
        Circle ans = circle2(a, b);

        Circle t = circle2(a, c);
        if (t.r > ans.r) ans = t;

        t = circle2(b, c);
        if (t.r > ans.r) ans = t;

        return ans;
    }

    long double aa = ax * ax + ay * ay;
    long double bb = bx * bx + by * by;
    long double cc = cx * cx + cy * cy;

    Point center{
        (aa * (by - cy) + bb * (cy - ay) + cc * (ay - by)) / d,
        (aa * (cx - bx) + bb * (ax - cx) + cc * (bx - ax)) / d
    };

    return {center, sqrtl(dist2(center, a))};
}

static Circle minimumEnclosingCircle(vector<Point> p) {
    if (p.empty())
        return {{0, 0}, 0};

    shuffle(p.begin(), p.end(), rng);

    Circle c{{0, 0}, -1};

    for (int i = 0; i < (int)p.size(); i++) {
        if (c.r >= 0 && inside(c, p[i]))
            continue;

        c = {p[i], 0};

        for (int j = 0; j < i; j++) {
            if (inside(c, p[j]))
                continue;

            c = circle2(p[i], p[j]);

            for (int k = 0; k < j; k++) {
                if (inside(c, p[k]))
                    continue;

                c = circle3(p[i], p[j], p[k]);
            }
        }
    }

    return c;
}

struct Node {
    int val;
    int sz;
    bool rev;
    uint32_t pri;
    Node *l, *r;

    Node(int v)
        : val(v), sz(1), rev(false),
          pri(rng()), l(nullptr), r(nullptr) {}
};

static int size(Node* t) {
    return t ? t->sz : 0;
}

static void pull(Node* t) {
    if (!t) return;
    t->sz = 1 + size(t->l) + size(t->r);
}

static void applyReverse(Node* t) {
    if (!t) return;
    t->rev ^= 1;
    swap(t->l, t->r);
}

static void push(Node* t) {
    if (!t || !t->rev)
        return;

    applyReverse(t->l);
    applyReverse(t->r);
    t->rev = false;
}

static void split(Node* t, int k, Node*& a, Node*& b) {
    if (!t) {
        a = b = nullptr;
        return;
    }

    push(t);

    if (size(t->l) >= k) {
        split(t->l, k, a, t->l);
        b = t;
        pull(b);
    } else {
        split(t->r, k - size(t->l) - 1, t->r, b);
        a = t;
        pull(a);
    }
}

static Node* merge(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;

    if (a->pri > b->pri) {
        push(a);
        a->r = merge(a->r, b);
        pull(a);
        return a;
    } else {
        push(b);
        b->l = merge(a, b->l);
        pull(b);
        return b;
    }
}

static Node* build(const vector<int>& v) {
    Node* root = nullptr;

    for (int x : v)
        root = merge(root, new Node(x));

    return root;
}

// Reverse [l, r], 1-indexed inclusive.
static void reverseRange(Node*& root, int l, int r) {
    Node *a, *b, *c;

    split(root, r, a, c);
    split(a, l - 1, a, b);

    applyReverse(b);

    root = merge(merge(a, b), c);
}

// Collect values from [l, r], 1-indexed inclusive.
static void collectRange(Node* t, int l, int r, vector<int>& out) {
    if (!t || l > r)
        return;

    Node *a, *b, *c;

    split(t, r, a, c);
    split(a, l - 1, a, b);

    function<void(Node*)> dfs = [&](Node* cur) {
        if (!cur) return;

        push(cur);
        dfs(cur->l);
        out.push_back(cur->val);
        dfs(cur->r);
    };

    dfs(b);

    // Restore the original treap structure.
    // Since split changed only temporary roots, the caller's
    // root is unaffected externally.
}

// Swap two fragments:
// [l1..r1] and [l2..r2], preserving the middle part.
static void swapFragments(Node*& root,
                          int l1, int r1,
                          int l2, int r2) {
    Node *a, *b, *mid, *c, *d, *e;

    split(root, l1 - 1, a, b);
    split(b, r1 - l1 + 1, b, c);
    split(c, l2 - r1 - 1, mid, c);
    split(c, r2 - l2 + 1, d, e);

    root = merge(
        a,
        merge(
            d,
            merge(
                mid,
                merge(b, e)
            )
        )
    );
}

// Replace [l, r] of rootA with the corresponding values from rootB.
static void crossSwap(Node*& rootA, Node*& rootB, int l, int r) {
    Node *a1, *midA, *a2;
    Node *b1, *midB, *b2;

    split(rootA, l - 1, a1, midA);
    split(midA, r - l + 1, midA, a2);

    split(rootB, l - 1, b1, midB);
    split(midB, r - l + 1, midB, b2);

    rootA = merge(a1, merge(midB, a2));
    rootB = merge(b1, merge(midA, b2));
}

// Extract [l, r] from a treap and return the extracted piece.
static Node* extractRange(Node*& root, int l, int r) {
    Node *a, *b, *c;

    split(root, r, a, c);
    split(a, l - 1, a, b);

    root = merge(a, c);
    return b;
}

static void collectAll(Node* t, vector<int>& out) {
    if (!t) return;

    push(t);
    collectAll(t->l, out);
    out.push_back(t->val);
    collectAll(t->r, out);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n), b(n);

    for (int& x : a)
        cin >> x;

    for (int& x : b)
        cin >> x;

    Node* roots[2];

    roots[0] = build(a);
    roots[1] = build(b);

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int id, l, r;
            cin >> id >> l >> r;

            reverseRange(roots[id], l, r);
        }
        else if (type == 2) {
            int id, l1, r1, l2, r2;
            cin >> id >> l1 >> r1 >> l2 >> r2;

            swapFragments(roots[id], l1, r1, l2, r2);
        }
        else if (type == 3) {
            int l, r;
            cin >> l >> r;

            crossSwap(roots[0], roots[1], l, r);
        }
        else if (type == 4) {
            int l, r;
            cin >> l >> r;

            vector<int> xs, ys;
            xs.reserve(r - l + 1);
            ys.reserve(r - l + 1);

            // Temporarily extract the requested ranges so that we can
            // traverse them directly and then restore both arrays.
            Node* partA = extractRange(roots[0], l, r);
            Node* partB = extractRange(roots[1], l, r);

            collectAll(partA, xs);
            collectAll(partB, ys);

            vector<Point> points;
            points.reserve(xs.size());

            for (int i = 0; i < (int)xs.size(); i++) {
                points.push_back({
                    (long double)xs[i],
                    (long double)ys[i]
                });
            }

            Circle c = minimumEnclosingCircle(points);

            cout << fixed << setprecision(2)
                 << (double)c.r << '\n';

            // Reinsert the extracted pieces at their original positions.
            Node *leftA, *rightA;
            split(roots[0], l - 1, leftA, rightA);
            roots[0] = merge(leftA, merge(partA, rightA));

            Node *leftB, *rightB;
            split(roots[1], l - 1, leftB, rightB);
            roots[1] = merge(leftB, merge(partB, rightB));
        }
    }

    return 0;
}
