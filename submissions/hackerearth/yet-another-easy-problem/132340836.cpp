
#include <iostream>
#include <algorithm>
#include <random>

using namespace std;

using ll = long long;
using ull = unsigned long long;

const ll SIZE = 1000000000000000000LL;

mt19937_64 rng(712367821);

struct Node {
    ll key, val, sum, pref;
    ull pri;
    Node *l, *r;

    Node(ll k, ll v) {
        key = k;
        val = sum = v;
        pref = max(0LL, v);
        pri = rng();
        l = r = nullptr;
    }
};

ll getSum(Node* t) {
    return t ? t->sum : 0LL;
}

ll getPref(Node* t) {
    return t ? t->pref : 0LL;
}

void pull(Node* t) {
    if (!t) return;

    t->sum = getSum(t->l) + t->val + getSum(t->r);
    t->pref = max(getPref(t->l),
                  getSum(t->l) + t->val + getPref(t->r));
}

// Split into keys < key and keys >= key.
void split(Node* t, ll key, Node*& a, Node*& b) {
    if (!t) {
        a = b = nullptr;
        return;
    }

    if (t->key < key) {
        split(t->r, key, t->r, b);
        a = t;
        pull(a);
    } else {
        split(t->l, key, a, t->l);
        b = t;
        pull(b);
    }
}

Node* merge(Node* a, Node* b) {
    if (!a) return b;
    if (!b) return a;

    if (a->pri > b->pri) {
        a->r = merge(a->r, b);
        pull(a);
        return a;
    }

    b->l = merge(a, b->l);
    pull(b);
    return b;
}

// Add delta to the difference-array entry at position key.
void addDelta(Node*& root, ll key, ll delta) {
    Node *a, *b, *c, *d;

    split(root, key, a, b);
    split(b, key + 1, c, d);

    if (c) {
        c->val += delta;
        pull(c);
    } else {
        c = new Node(key, delta);
    }

    root = merge(a, merge(c, d));
}

// Maximum value in A[L...R].
ll queryMax(Node*& root, ll L, ll R) {
    Node *a, *b, *mid, *c;

    // Entries at positions <= L determine A[L].
    split(root, L + 1, a, b);

    // Entries in (L, R] determine subsequent values.
    split(b, R + 1, mid, c);

    ll ans = 1 + getSum(a) + getPref(mid);

    root = merge(a, merge(mid, c));

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    Node* root = nullptr;
    ll last = 0;

    while (q--) {
        int type;
        ll L, R;
        cin >> type >> L >> R;

        // Decode the online query exactly as specified.
        L = (L + last) % SIZE + 1;
        R = (R + last) % SIZE + 1;

        if (L > R)
            swap(L, R);

        if (type == 1) {
            ll x;
            cin >> x;

            addDelta(root, L, x);
            addDelta(root, R + 1, -x);
        } else {
            ll ans = queryMax(root, L, R);
            cout << ans << '\n';
            last = ans;
        }
    }

    return 0;
}
