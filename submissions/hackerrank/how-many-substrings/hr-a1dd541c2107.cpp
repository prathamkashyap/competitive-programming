#include <algorithm>
#include <cassert>
#include <cstring>
#include <iostream>
#include <vector>
#include <utility>

using namespace std;
using ll = long long;

static const int MAXN = 201010;

namespace bit {
    ll c[MAXN], cc[MAXN];

    inline int lowbit(int x) {
        return x & -x;
    }

    void add(int x, ll v) {
        for (int i = x; i < MAXN; i += lowbit(i)) {
            c[i] += v;
            cc[i] += 1LL * x * v;
        }
    }

    void add(int l, int r, ll v) {
        if (l > r) return;

        assert(l > 0 && r < MAXN - 1);

        add(l, v);
        add(r + 1, -v);
    }

    ll sum(int x) {
        ll ret = 0;

        for (int i = x; i > 0; i -= lowbit(i)) {
            ret += 1LL * (x + 1) * c[i] - cc[i];
        }

        return ret;
    }
}

namespace lct_sam {
    struct P;
    extern P* const null;

    struct P {
        P *fa, *ls, *rs;
        int last;

        bool has_fa() const {
            return fa->ls == this || fa->rs == this;
        }

        bool d() const {
            return fa->ls == this;
        }

        P*& c(bool x) {
            return x ? ls : rs;
        }

        P* up() {
            return this;
        }

        void down() {
            if (ls != null) ls->last = last;
            if (rs != null) rs->last = last;
        }

        void all_down() {
            if (has_fa()) fa->all_down();
            down();
        }
    };

    P nullNode;
    P* const null = &nullNode;

    P pool[MAXN];
    P* pit = pool;
    P* G[MAXN];

    int t[MAXN][26];
    int len[MAXN] = {-1};
    int fa[MAXN];

    int sz = 2;
    int last = 1;

    void rot(P* o) {
        bool dd = o->d();
        P *f = o->fa, *child = o->c(!dd);

        if (f->has_fa()) {
            f->fa->c(f->d()) = o;
        }

        o->fa = f->fa;

        if (child != null) {
            child->fa = f;
        }

        f->c(dd) = child;
        o->c(!dd) = f->up();
        f->fa = o;
    }

    void splay(P* o) {
        o->all_down();

        while (o->has_fa()) {
            if (o->fa->has_fa()) {
                rot(o->d() ^ o->fa->d() ? o : o->fa);
            }

            rot(o);
        }

        o->up();
    }

    void access(int lastValue, P* u, P* v = null) {
        if (u == null) {
            v->last = lastValue;
            return;
        }

        splay(u);

        P* leftmost = u;

        while (leftmost->ls != null) {
            leftmost = leftmost->ls;
        }

        int L = len[fa[leftmost - pool]] + 1;
        int R = len[u - pool];

        // Remove the previous contribution.
        if (u->last != 0) {
            bit::add(
                u->last - R + 2,
                u->last - L + 2,
                1
            );
        } else {
            bit::add(1, 1, R - L + 1);
        }

        // Add the contribution for the new endpoint.
        bit::add(
            lastValue - R + 2,
            lastValue - L + 2,
            -1
        );

        u->rs = v;

        access(lastValue, u->up()->fa, u);
    }

    void insert(P* u, P* v, P* tnode) {
        if (v != null) {
            splay(v);
            v->rs = null;
        }

        splay(u);

        u->fa = tnode;
        tnode->fa = v;
    }

    void ins(int ch, int pp) {
        int p = last;
        int np = last = sz++;

        len[np] = len[p] + 1;

        while (p && !t[p][ch]) {
            t[p][ch] = np;
            p = fa[p];
        }

        if (!p) {
            fa[np] = 1;
        } else {
            int q = t[p][ch];

            if (len[p] + 1 == len[q]) {
                fa[np] = q;
                G[np]->fa = G[q];
            } else {
                int nq = sz++;

                len[nq] = len[p] + 1;
                memcpy(t[nq], t[q], sizeof(t[0]));

                insert(G[q], G[fa[q]], G[nq]);

                G[nq]->last = G[q]->last;

                fa[nq] = fa[q];
                fa[np] = fa[q] = nq;
                G[np]->fa = G[nq];

                while (t[p][ch] == q) {
                    t[p][ch] = nq;
                    p = fa[p];
                }
            }
        }

        access(pp + 1, G[np]);
    }

    void init() {
        nullNode.fa = nullNode.ls = nullNode.rs = null;
        nullNode.last = 0;

        ++pit;

        for (int i = 1; i < MAXN; ++i) {
            G[i] = pit++;
            G[i]->ls = G[i]->rs = G[i]->fa = null;
            G[i]->last = 0;
        }

        G[1] = null;
    }
}

struct Query {
    int l, id;
};

static char s[MAXN];
static vector<Query> queries[MAXN];
static ll ans[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    cin >> s;

    lct_sam::init();

    // Queries are grouped by their right endpoint.
    for (int i = 0; i < q; ++i) {
        int l, r;
        cin >> l >> r;
        queries[r].push_back({l, i});
    }

    // Extend the suffix automaton one character at a time.
    for (int i = 0; i < n; ++i) {
        lct_sam::ins(s[i] - 'a', i);

        // Answer every query whose right endpoint is i.
        for (const Query& query : queries[i]) {
            ans[query.id] = bit::sum(query.l + 1);
        }
    }

    for (int i = 0; i < q; ++i) {
        cout << ans[i] << '\n';
    }

    return 0;
}
