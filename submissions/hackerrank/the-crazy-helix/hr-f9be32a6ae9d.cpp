#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    int sz;
    unsigned int pri;
    bool rev;
    Node *l, *r, *p;

    Node(int v, unsigned int priority)
        : val(v), sz(1), pri(priority), rev(false),
          l(nullptr), r(nullptr), p(nullptr) {}
};

mt19937 rng(712367821);

int getSize(Node* t) {
    return t ? t->sz : 0;
}

void pull(Node* t) {
    if (!t)
        return;

    t->sz = 1 + getSize(t->l) + getSize(t->r);

    if (t->l)
        t->l->p = t;

    if (t->r)
        t->r->p = t;
}

void applyReverse(Node* t) {
    if (!t)
        return;

    t->rev ^= 1;
    swap(t->l, t->r);
}

void push(Node* t) {
    if (!t || !t->rev)
        return;

    applyReverse(t->l);
    applyReverse(t->r);
    t->rev = false;
}

void split(Node* t, int k, Node*& a, Node*& b) {
    if (!t) {
        a = b = nullptr;
        return;
    }

    push(t);

    if (getSize(t->l) >= k) {
        split(t->l, k, a, t->l);

        if (t->l)
            t->l->p = t;

        b = t;
        b->p = nullptr;

        pull(b);

        if (a)
            a->p = nullptr;
    }
    else {
        split(t->r, k - getSize(t->l) - 1, t->r, b);

        if (t->r)
            t->r->p = t;

        a = t;
        a->p = nullptr;

        pull(a);

        if (b)
            b->p = nullptr;
    }
}

Node* mergeTreap(Node* a, Node* b) {
    if (!a) {
        if (b)
            b->p = nullptr;
        return b;
    }

    if (!b) {
        a->p = nullptr;
        return a;
    }

    if (a->pri > b->pri) {
        push(a);

        a->r = mergeTreap(a->r, b);

        if (a->r)
            a->r->p = a;

        pull(a);
        a->p = nullptr;

        return a;
    }
    else {
        push(b);

        b->l = mergeTreap(a, b->l);

        if (b->l)
            b->l->p = b;

        pull(b);
        b->p = nullptr;

        return b;
    }
}

void reverseRange(Node*& root, int l, int r) {
    Node *a, *b, *c;

    split(root, r, a, c);
    split(a, l - 1, a, b);

    applyReverse(b);

    root = mergeTreap(mergeTreap(a, b), c);

    if (root)
        root->p = nullptr;
}

Node* kth(Node* root, int k) {
    Node* cur = root;

    while (cur) {
        push(cur);

        int leftSize = getSize(cur->l);

        if (k == leftSize + 1)
            return cur;

        if (k <= leftSize) {
            cur = cur->l;
        }
        else {
            k -= leftSize + 1;
            cur = cur->r;
        }
    }

    return nullptr;
}

void pushPath(Node* x) {
    vector<Node*> path;

    for (Node* cur = x; cur; cur = cur->p)
        path.push_back(cur);

    reverse(path.begin(), path.end());

    for (Node* cur : path)
        push(cur);
}

int getPosition(Node* x) {
    pushPath(x);

    int pos = getSize(x->l) + 1;

    for (Node* cur = x; cur->p; cur = cur->p) {
        Node* parent = cur->p;

        if (cur == parent->r)
            pos += getSize(parent->l) + 1;
    }

    return pos;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    vector<Node*> nodes(N + 1);

    Node* root = nullptr;

    for (int i = 1; i <= N; i++) {
        nodes[i] = new Node(i, rng());
        root = mergeTreap(root, nodes[i]);
    }

    while (Q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int A, B;
            cin >> A >> B;

            reverseRange(root, A, B);
        }
        else if (type == 2) {
            int A;
            cin >> A;

            cout << "element " << A
                 << " is at position "
                 << getPosition(nodes[A])
                 << '\n';
        }
        else if (type == 3) {
            int A;
            cin >> A;

            Node* node = kth(root, A);

            cout << "element at position " << A
                 << " is " << node->val
                 << '\n';
        }
    }

    return 0;
}
