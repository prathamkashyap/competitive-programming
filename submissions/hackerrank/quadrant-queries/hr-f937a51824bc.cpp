#include <iostream>
#include <vector>
#include <array>
#include <string>

using namespace std;

class SegmentTree {
private:
    int n;
    vector<array<int, 4>> tree;
    vector<int> lazy;

    array<int, 4> merge(const array<int, 4>& a,
                        const array<int, 4>& b) {
        return {
            a[0] + b[0],
            a[1] + b[1],
            a[2] + b[2],
            a[3] + b[3]
        };
    }

    void apply(int node, int mask) {
        array<int, 4> q = tree[node];

        if (mask == 1) {
            tree[node] = {q[3], q[2], q[1], q[0]};
        } else if (mask == 2) {
            tree[node] = {q[1], q[0], q[3], q[2]};
        } else if (mask == 3) {
            tree[node] = {q[2], q[3], q[0], q[1]};
        }

        lazy[node] ^= mask;
    }

    void push(int node) {
        if (lazy[node] == 0) {
            return;
        }

        apply(node * 2, lazy[node]);
        apply(node * 2 + 1, lazy[node]);

        lazy[node] = 0;
    }

    void build(int node, int left, int right,
               const vector<array<int, 4>>& points) {
        if (left == right) {
            tree[node] = points[left];
            return;
        }

        int mid = left + (right - left) / 2;

        build(node * 2, left, mid, points);
        build(node * 2 + 1, mid + 1, right, points);

        tree[node] = merge(tree[node * 2],
                           tree[node * 2 + 1]);
    }

    void update(int node, int left, int right,
                int ql, int qr, int mask) {
        if (ql <= left && right <= qr) {
            apply(node, mask);
            return;
        }

        push(node);

        int mid = left + (right - left) / 2;

        if (ql <= mid) {
            update(node * 2, left, mid, ql, qr, mask);
        }

        if (qr > mid) {
            update(node * 2 + 1, mid + 1, right,
                   ql, qr, mask);
        }

        tree[node] = merge(tree[node * 2],
                           tree[node * 2 + 1]);
    }

    array<int, 4> query(int node, int left, int right,
                        int ql, int qr) {
        if (ql <= left && right <= qr) {
            return tree[node];
        }

        push(node);

        int mid = left + (right - left) / 2;

        if (qr <= mid) {
            return query(node * 2, left, mid, ql, qr);
        }

        if (ql > mid) {
            return query(node * 2 + 1, mid + 1, right,
                         ql, qr);
        }

        array<int, 4> a = query(
            node * 2, left, mid, ql, qr
        );

        array<int, 4> b = query(
            node * 2 + 1, mid + 1, right, ql, qr
        );

        return merge(a, b);
    }

public:
    explicit SegmentTree(const vector<array<int, 4>>& points) {
        n = static_cast<int>(points.size());
        tree.resize(4 * n);
        lazy.assign(4 * n, 0);
        build(1, 0, n - 1, points);
    }

    void reflectX(int left, int right) {
        update(1, 0, n - 1, left, right, 1);
    }

    void reflectY(int left, int right) {
        update(1, 0, n - 1, left, right, 2);
    }

    array<int, 4> count(int left, int right) {
        return query(1, 0, n - 1, left, right);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<array<int, 4>> points(n);

    for (int i = 0; i < n; ++i) {
        int x, y;
        cin >> x >> y;

        points[i] = {0, 0, 0, 0};

        if (x > 0 && y > 0) {
            points[i][0] = 1;
        } else if (x < 0 && y > 0) {
            points[i][1] = 1;
        } else if (x < 0 && y < 0) {
            points[i][2] = 1;
        } else {
            points[i][3] = 1;
        }
    }

    SegmentTree seg(points);

    int q;
    cin >> q;

    while (q--) {
        char type;
        int l, r;

        cin >> type >> l >> r;

        --l;
        --r;

        if (type == 'X') {
            seg.reflectX(l, r);
        } else if (type == 'Y') {
            seg.reflectY(l, r);
        } else if (type == 'C') {
            array<int, 4> result = seg.count(l, r);

            cout << result[0] << ' '
                 << result[1] << ' '
                 << result[2] << ' '
                 << result[3] << '\n';
        }
    }

    return 0;
}
