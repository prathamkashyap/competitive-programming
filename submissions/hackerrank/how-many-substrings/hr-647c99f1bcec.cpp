
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

static const int MAXN = 100005;
static const int MAXST = 2 * MAXN + 10;
static const int MAXSEG = 4 * MAXN + 10;

int n, q;
int samNext[MAXST][26];
int samLink[MAXST], samLen[MAXST];
int samSize, samLast;

struct SegmentTree {
    int lazy[MAXSEG]{};
    ll sum[MAXSEG]{};

    void apply(int node, int l, int r, int v) {
        lazy[node] += v;
        sum[node] += 1LL * (r - l + 1) * v;
    }

    void push(int node, int l, int r) {
        if (lazy[node] == 0 || l == r) return;

        int mid = (l + r) / 2;
        apply(node * 2, l, mid, lazy[node]);
        apply(node * 2 + 1, mid + 1, r, lazy[node]);
        lazy[node] = 0;
    }

    void add(int node, int l, int r, int ql, int qr, int v) {
        if (ql > r || qr < l || ql > qr) return;

        if (ql <= l && r <= qr) {
            apply(node, l, r, v);
            return;
        }

        push(node, l, r);

        int mid = (l + r) / 2;

        if (ql <= mid)
            add(node * 2, l, mid, ql, qr, v);

        if (qr > mid)
            add(node * 2 + 1, mid + 1, r, ql, qr, v);

        sum[node] = sum[node * 2] + sum[node * 2 + 1];
    }

    ll query(int node, int l, int r, int ql, int qr) {
        if (ql > r || qr < l || ql > qr) return 0;

        if (ql <= l && r <= qr)
            return sum[node];

        push(node, l, r);

        int mid = (l + r) / 2;
        ll res = 0;

        if (ql <= mid)
            res += query(node * 2, l, mid, ql, qr);

        if (qr > mid)
            res += query(node * 2 + 1, mid + 1, r, ql, qr);

        return res;
    }

    void addRange(int l, int r, int v) {
        l = max(l, 1);
        r = min(r, n);

        if (l <= r)
            add(1, 1, n, l, r, v);
    }

    ll rangeSum(int l, int r) {
        l = max(l, 1);
        r = min(r, n);

        if (l > r) return 0;

        return query(1, 1, n, l, r);
    }

    void changeLast(int prev, int now, int L, int R) {
        if (L > R) return;

        if (prev != 0)
            addRange(prev - R + 1, prev - L + 1, -1);

        addRange(now - R + 1, now - L + 1, 1);
    }
};

SegmentTree seg;

namespace LCT {
    int chL[MAXST], chR[MAXST], fa[MAXST], lastPos[MAXST];
    int stk[MAXST];

    inline bool isRoot(int x) {
        int f = fa[x];
        return f == 0 || (chL[f] != x && chR[f] != x);
    }

    inline void rotateLeft(int x) {
        int y = fa[x], z = fa[y];

        chR[y] = chL[x];
        if (chL[x]) fa[chL[x]] = y;

        fa[x] = z;

        if (chL[z] == y) chL[z] = x;
        else if (chR[z] == y) chR[z] = x;

        chL[x] = y;
        fa[y] = x;
    }

    inline void rotateRight(int x) {
        int y = fa[x], z = fa[y];

        chL[y] = chR[x];
        if (chR[x]) fa[chR[x]] = y;

        fa[x] = z;

        if (chL[z] == y) chL[z] = x;
        else if (chR[z] == y) chR[z] = x;

        chR[x] = y;
        fa[y] = x;
    }

    inline void pushDown(int x) {
        if (chL[x]) lastPos[chL[x]] = lastPos[x];
        if (chR[x]) lastPos[chR[x]] = lastPos[x];
    }

    void splay(int x) {
        int top = 0;
        stk[++top] = x;

        for (int v = x; !isRoot(v); v = fa[v])
            stk[++top] = fa[v];

        while (top)
            pushDown(stk[top--]);

        while (!isRoot(x)) {
            int y = fa[x], z = fa[y];

            if (isRoot(y)) {
                if (chL[y] == x) rotateRight(x);
                else rotateLeft(x);
            } else if (chR[z] == y) {
                if (chR[y] == x) {
                    rotateLeft(y);
                    rotateLeft(x);
                } else {
                    rotateRight(x);
                    rotateLeft(x);
                }
            } else {
                if (chL[y] == x) {
                    rotateRight(y);
                    rotateRight(x);
                } else {
                    rotateLeft(x);
                    rotateRight(x);
                }
            }
        }
    }

    void access(int x, int cover) {
        int y = 0;

        while (x) {
            splay(x);
            pushDown(x);
            chR[x] = 0;

            int z = x;

            while (chL[z])
                z = chL[z];

            int L = samLen[samLink[z]] + 1;

            splay(z);
            splay(x);

            z = x;

            while (chR[z])
                z = chR[z];

            int R = samLen[z];

            splay(z);
            splay(x);

            seg.changeLast(lastPos[x], cover, L, R);

            chR[x] = y;
            lastPos[x] = cover;

            y = x;
            x = fa[x];
        }
    }

    void setFather(int x, int y, int pos) {
        fa[x] = y;
        access(x, pos);
    }

    void split(int x, int y, int d) {
        splay(y);
        pushDown(y);
        chR[y] = 0;

        fa[d] = y;

        splay(x);
        fa[x] = d;

        lastPos[d] = lastPos[x];
    }
}

void initSAM() {
    samSize = samLast = 1;
}

void extendSAM(int c, int pos) {
    int cur = ++samSize;
    samLen[cur] = samLen[samLast] + 1;

    int p = samLast;
    samLast = cur;

    while (p && samNext[p][c] == 0) {
        samNext[p][c] = cur;
        p = samLink[p];
    }

    if (!p) {
        samLink[cur] = 1;
        LCT::setFather(cur, 1, pos);
        return;
    }

    int q = samNext[p][c];

    if (samLen[q] == samLen[p] + 1) {
        samLink[cur] = q;
        LCT::setFather(cur, q, pos);
        return;
    }

    int clone = ++samSize;

    samLen[clone] = samLen[p] + 1;
    samLink[clone] = samLink[q];

    int oldLink = samLink[q];

    samLink[q] = samLink[cur] = clone;

    LCT::split(q, oldLink, clone);
    LCT::setFather(cur, clone, pos);

    for (int i = 0; i < 26; ++i)
        samNext[clone][i] = samNext[q][i];

    while (p && samNext[p][c] == q) {
        samNext[p][c] = clone;
        p = samLink[p];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> n >> Q;

    string s;
    cin >> s;

    vector<vector<pair<int, int>>> ending(n + 1);

    for (int id = 0; id < Q; ++id) {
        int l, r;
        cin >> l >> r;

        ++l;
        ++r;

        ending[r].push_back({l, id});
    }

    initSAM();

    vector<ll> ans(Q);

    for (int i = 1; i <= n; ++i) {
        extendSAM(s[i - 1] - 'a', i);

        for (auto [l, id] : ending[i])
            ans[id] = seg.rangeSum(l, n);
    }

    for (ll value : ans)
        cout << value << '\n';

    return 0;
}
