#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>

using namespace std;

using ll = long long;

const ll NEG_INF = numeric_limits<ll>::lowest() / 4;

class SegmentTree {
    int n;
    vector<ll> tree, lazy;

    void apply(int node, ll value) {
        tree[node] += value;
        lazy[node] += value;
    }

    void push(int node) {
        if (lazy[node] == 0)
            return;

        apply(node * 2, lazy[node]);
        apply(node * 2 + 1, lazy[node]);
        lazy[node] = 0;
    }

    void update(int node, int left, int right,
                int ql, int qr, ll value) {
        if (qr <= left || right <= ql)
            return;

        if (ql <= left && right <= qr) {
            apply(node, value);
            return;
        }

        push(node);

        int mid = (left + right) / 2;

        update(node * 2, left, mid, ql, qr, value);
        update(node * 2 + 1, mid, right, ql, qr, value);

        tree[node] = max(tree[node * 2], tree[node * 2 + 1]);
    }

    ll query(int node, int left, int right,
             int ql, int qr) {
        if (qr <= left || right <= ql)
            return NEG_INF;

        if (ql <= left && right <= qr)
            return tree[node];

        push(node);

        int mid = (left + right) / 2;

        return max(
            query(node * 2, left, mid, ql, qr),
            query(node * 2 + 1, mid, right, ql, qr)
        );
    }

public:
    explicit SegmentTree(int size) : n(size) {
        tree.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
    }

    void rangeAdd(int left, int right, ll value) {
        if (left < right)
            update(1, 0, n, left, right, value);
    }

    ll rangeMax(int left, int right) {
        if (left >= right)
            return NEG_INF;

        return query(1, 0, n, left, right);
    }

    ll pointQuery(int index) {
        return rangeMax(index, index + 1);
    }
};

struct Restaurant {
    int x;
    ll a, b;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Restaurant> restaurants(n);
    vector<int> coordinates(n);

    for (int i = 0; i < n; i++) {
        cin >> restaurants[i].x
            >> restaurants[i].a
            >> restaurants[i].b;

        coordinates[i] = restaurants[i].x;
    }

    sort(coordinates.begin(), coordinates.end());
    coordinates.erase(
        unique(coordinates.begin(), coordinates.end()),
        coordinates.end()
    );

    int m = coordinates.size();

    SegmentTree pref(m);
    SegmentTree suff(m);

    ll answer = 0;

    for (int i = 0; i < n; i++) {
        int x = lower_bound(
            coordinates.begin(),
            coordinates.end(),
            restaurants[i].x
        ) - coordinates.begin();

        ll a = restaurants[i].a;
        ll b = restaurants[i].b;

        ll currentPref = pref.pointQuery(x);
        ll currentSuff = suff.pointQuery(x);

        ll bestLeft = suff.rangeMax(0, x + 1) - currentSuff;
        ll bestRight = pref.rangeMax(x, m) - currentPref;

        ll happiness = max(bestLeft, bestRight) + a;

        answer = max(answer, happiness);

        pref.rangeAdd(x, m, -b);
        suff.rangeAdd(0, x + 1, -b);

        pref.rangeAdd(x, x + 1, happiness);
        suff.rangeAdd(x, x + 1, happiness);
    }

    cout << answer << '\n';

    return 0;
}
