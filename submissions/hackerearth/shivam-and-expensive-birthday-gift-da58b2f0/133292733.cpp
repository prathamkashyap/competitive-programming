#include <iostream>
#include <vector>

using namespace std;

struct FenwickTree {
    int n;
    vector<int> tree;

    explicit FenwickTree(int n) : n(n), tree(n + 1, 0) {}

    void add(int idx, int delta) {
        for (; idx <= n; idx += idx & -idx) {
            tree[idx] += delta;
        }
    }

    int prefixSum(int idx) const {
        int sum = 0;
        for (; idx > 0; idx -= idx & -idx) {
            sum += tree[idx];
        }
        return sum;
    }

    int rangeQuery(int l, int r) const {
        if (l > r) return 0;
        return prefixSum(r) - prefixSum(l - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    FenwickTree bit(n);
    vector<int> cur_ones(n + 1, 0);

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int x;
            cin >> x;
            ++cur_ones[x];
            bit.add(x, 1);
        } else if (type == 2) {
            int x;
            cin >> x;
            if (cur_ones[x] > 0) {
                --cur_ones[x];
                bit.add(x, -1);
            }
        } else if (type == 3) {
            int x, y;
            cin >> x >> y;
            cout << bit.rangeQuery(x, y) << '\n';
        }
    }

    return 0;
}
