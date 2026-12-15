#include <iostream>
#include <vector>
#include <random>
#include <cstdlib>
#include <fstream>

using namespace std;
using ll = long long;
using ull = unsigned long long;

struct Node {
    int val, size;
    ll sum;
    ull pri;
    Node *left, *right;

    Node(int v, ull p) : val(v), size(1), sum(v), pri(p),
                         left(nullptr), right(nullptr) {}
};

mt19937_64 rng(712367821);

int sz(Node* t) { return t ? t->size : 0; }
ll sm(Node* t) { return t ? t->sum : 0; }

void pull(Node* t) {
    if (t) {
        t->size = 1 + sz(t->left) + sz(t->right);
        t->sum = t->val + sm(t->left) + sm(t->right);
    }
}

Node* merge(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;

    if (a->pri > b->pri) {
        a->right = merge(a->right, b);
        pull(a);
        return a;
    }

    b->left = merge(a, b->left);
    pull(b);
    return b;
}

void split(Node* t, int k, Node*& a, Node*& b) {
    if (!t) {
        a = b = nullptr;
        return;
    }

    if (sz(t->left) >= k) {
        split(t->left, k, a, t->left);
        b = t;
    } else {
        split(t->right, k - sz(t->left) - 1, t->right, b);
        a = t;
    }

    pull(t);
}

ll rangeSum(Node*& root, int l, int r) {
    Node *a, *b, *c;
    split(root, l, a, b);
    split(b, r - l, b, c);
    ll result = sm(b);
    root = merge(a, merge(b, c));
    return result;
}

void swapRanges(Node*& a, int x, Node*& b, int y, int len) {
    Node *al, *am, *ar, *bl, *bm, *br, *t;

    split(a, x, al, t);
    split(t, len, am, ar);
    split(b, y, bl, t);
    split(t, len, bm, br);

    a = merge(al, merge(bm, ar));
    b = merge(bl, merge(am, br));
}

vector<ll> solve(vector<int> a, vector<vector<int>> queries) {
    Node *odd = nullptr, *even = nullptr;

    for (int i = 0; i < (int)a.size(); ++i) {
        Node* node = new Node(a[i], rng());

        if (i % 2 == 0) odd = merge(odd, node);
        else even = merge(even, node);
    }

    vector<ll> ans;
    ans.reserve(queries.size());

    for (const auto& qu : queries) {
        int type = qu[0], l = qu[1], r = qu[2];

        if (type == 1) {
            int len = (r - l + 1) / 2;

            if (l % 2 == 1) {
                int start = (l - 1) / 2;
                swapRanges(odd, start, even, start, len);
            } else {
                swapRanges(odd, l / 2, even, l / 2 - 1, len);
            }
        } else {
            ll result = rangeSum(odd, l / 2, (r + 1) / 2)
                      + rangeSum(even, (l - 1) / 2, r / 2);
            ans.push_back(result);
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n);
    for (int& x : a) cin >> x;

    vector<vector<int>> queries(q, vector<int>(3));
    for (auto& qu : queries)
        cin >> qu[0] >> qu[1] >> qu[2];

    vector<ll> result = solve(a, queries);

    const char* path = getenv("OUTPUT_PATH");
    ofstream fout;
    ostream* out = &cout;

    if (path) {
        fout.open(path);
        out = &fout;
    }

    for (ll x : result)
        *out << x << '\n';

    return 0;
}
