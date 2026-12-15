#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 1000000007LL;

struct Node {
    int all = 0;
    int left = 0;
    int right = 0;
    int other = 0;
};

class SegmentTree {
private:
    int n;
    vector<Node> tree;

    void pull(int p) {
        int lc = p << 1;
        int rc = lc | 1;

        int la = tree[lc].all;
        int ra = tree[rc].all;

        tree[p].other =
            tree[lc].other +
            tree[rc].other;

        tree[p].all = min(la, ra);

        tree[p].left = la - tree[p].all;
        tree[p].right = ra - tree[p].all;

        int tl =
            tree[rc].left -
            min(tree[rc].left, tree[p].left);

        int tr =
            tree[lc].right -
            min(tree[lc].right, tree[p].right);

        tree[p].other +=
            tl + tr - min(tl, tr);

        tree[p].left += tree[lc].left;
        tree[p].right += tree[rc].right;
    }

    void update(int p, int l, int r, int pos, int delta) {
        if (pos < l || pos > r)
            return;

        if (l == r) {
            tree[p].all += delta;
            return;
        }

        int mid = (l + r) >> 1;

        if (pos <= mid)
            update(p << 1, l, mid, pos, delta);
        else
            update(p << 1 | 1, mid + 1, r, pos, delta);

        pull(p);
    }

public:
    SegmentTree(int n) : n(n) {
        tree.resize(4 * n + 5);
    }

    void update(int pos, int delta) {
        update(1, 0, n - 1, pos, delta);
    }

    int answer() const {
        return tree[1].all +
               tree[1].left +
               tree[1].right +
               tree[1].other;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);

    vector<int> coords;
    coords.reserve(3 * n);

    auto addCoords = [&](int x) {
        coords.push_back(x);
        coords.push_back(x - 1);
        coords.push_back(x + 1);
    };

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        addCoords(a[i]);
    }

    int q;
    cin >> q;

    vector<int> pos(q);
    vector<int> value(q);

    for (int i = 0; i < q; i++) {
        cin >> pos[i] >> value[i];
        --pos[i];

        addCoords(value[i]);
    }

    sort(coords.begin(), coords.end());
    coords.erase(
        unique(coords.begin(), coords.end()),
        coords.end()
    );

    auto getId = [&](int x) {
        return (int)(
            lower_bound(
                coords.begin(),
                coords.end(),
                x
            ) - coords.begin()
        );
    };

    SegmentTree st(coords.size());

    for (int x : a)
        st.update(getId(x), 1);

    ll answer = 0;

    for (int i = 0; i < q; i++) {
        st.update(getId(a[pos[i]]), -1);

        a[pos[i]] = value[i];

        st.update(getId(a[pos[i]]), 1);

        ll ways = st.answer();

        answer =
            (answer + ways * (i + 1LL)) % MOD;
    }

    cout << answer << '\n';

    return 0;
}
