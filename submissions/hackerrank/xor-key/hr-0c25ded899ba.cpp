#include <iostream>
#include <vector>

using namespace std;

constexpr int MAX_BIT = 15; // Supports values up to 2^16 - 1 (constraints: < 2^15)

struct Node {
    int child[2] = {0, 0};
    int cnt = 0;
};

class PersistentTrie {
private:
    vector<Node> tree;

public:
    PersistentTrie(int maxElements) {
        tree.reserve((maxElements + 1) * (MAX_BIT + 2));
        tree.emplace_back(); // Node 0 acts as the null/empty node
    }

    int insert(int prevRoot, int val) {
        int newRoot = static_cast<int>(tree.size());
        tree.push_back(tree[prevRoot]);
        tree[newRoot].cnt++;

        int curr = newRoot;
        int prev = prevRoot;

        for (int b = MAX_BIT; b >= 0; --b) {
            int bit = (val >> b) & 1;
            int prevChild = tree[prev].child[bit];

            int nextNode = static_cast<int>(tree.size());
            tree.push_back(tree[prevChild]);
            tree[nextNode].cnt++;

            tree[curr].child[bit] = nextNode;
            curr = nextNode;
            prev = prevChild;
        }

        return newRoot;
    }

    int queryMaxXor(int rootL, int rootR, int a) const {
        int ans = 0;

        for (int b = MAX_BIT; b >= 0; --b) {
            int bit = (a >> b) & 1;
            int want = bit ^ 1; // Opposite bit maximizes XOR

            int childL = tree[rootL].child[want];
            int childR = tree[rootR].child[want];

            // Check if any element in range [p, q] has this desired bit
            if (tree[childR].cnt - tree[childL].cnt > 0) {
                ans |= (1 << b);
                rootL = childL;
                rootR = childR;
            } else {
                rootL = tree[rootL].child[bit];
                rootR = tree[rootR].child[bit];
            }
        }

        return ans;
    }
};

void solve() {
    int n, q;
    if (!(cin >> n >> q)) return;

    PersistentTrie trie(n);
    vector<int> roots(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        roots[i] = trie.insert(roots[i - 1], x);
    }

    while (q--) {
        int a, p, qIdx;
        cin >> a >> p >> qIdx;
        cout << trie.queryMaxXor(roots[p - 1], roots[qIdx], a) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
