#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <climits>

using namespace std;
using ll = long long;

vector<int> buildSuffixArray(const string& s) {
    string t = s + '$';
    int n = (int)t.size();

    vector<int> p(n), c(n);
    vector<int> cnt(max(256, n), 0);

    for (unsigned char ch : t) {
        cnt[ch]++;
    }

    for (int i = 1; i < (int)cnt.size(); ++i) {
        cnt[i] += cnt[i - 1];
    }

    for (int i = n - 1; i >= 0; --i) {
        p[--cnt[(unsigned char)t[i]]] = i;
    }

    int classes = 1;
    c[p[0]] = 0;

    for (int i = 1; i < n; ++i) {
        if (t[p[i]] != t[p[i - 1]]) {
            ++classes;
        }
        c[p[i]] = classes - 1;
    }

    for (int len = 1; len < n; len *= 2) {
        vector<int> pn(n);

        for (int i = 0; i < n; ++i) {
            pn[i] = p[i] - len;
            if (pn[i] < 0) {
                pn[i] += n;
            }
        }

        cnt.assign(classes, 0);

        for (int i = 0; i < n; ++i) {
            cnt[c[pn[i]]]++;
        }

        for (int i = 1; i < classes; ++i) {
            cnt[i] += cnt[i - 1];
        }

        for (int i = n - 1; i >= 0; --i) {
            p[--cnt[c[pn[i]]]] = pn[i];
        }

        vector<int> cn(n);
        cn[p[0]] = 0;
        int newClasses = 1;

        for (int i = 1; i < n; ++i) {
            pair<int, int> prev = {
                c[p[i - 1]],
                c[(p[i - 1] + len) % n]
            };

            pair<int, int> cur = {
                c[p[i]],
                c[(p[i] + len) % n]
            };

            if (cur != prev) {
                ++newClasses;
            }

            cn[p[i]] = newClasses - 1;
        }

        c.swap(cn);
        classes = newClasses;

        if (classes == n) {
            break;
        }
    }

    vector<int> sa;
    sa.reserve(s.size());

    for (int x : p) {
        if (x < (int)s.size()) {
            sa.push_back(x);
        }
    }

    return sa;
}

class MinSparseTable {
    vector<int> lg;
    vector<vector<int>> st;

public:
    explicit MinSparseTable(const vector<int>& values) {
        int n = (int)values.size();

        lg.assign(n + 1, 0);

        for (int i = 2; i <= n; ++i) {
            lg[i] = lg[i / 2] + 1;
        }

        int levels = lg[n] + 1;
        st.assign(levels, vector<int>(n));

        st[0] = values;

        for (int k = 1; k < levels; ++k) {
            int span = 1 << k;
            int half = span >> 1;

            for (int i = 0; i + span <= n; ++i) {
                st[k][i] = min(
                    st[k - 1][i],
                    st[k - 1][i + half]
                );
            }
        }
    }

    int query(int l, int r) const {
        if (l > r) {
            return INT_MAX;
        }

        int k = lg[r - l + 1];

        return min(
            st[k][l],
            st[k][r - (1 << k) + 1]
        );
    }
};

bool hasEarlierOccurrence(
    int pos,
    int len,
    const vector<int>& rank,
    const MinSparseTable& lcpRmq,
    const MinSparseTable& suffixPosRmq
) {
    int n = (int)rank.size();
    int r = rank[pos];

    // Find the leftmost suffix-array rank sharing
    // a prefix of length 'len' with suffix pos.
    int lo = 0, hi = r;

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;

        if (lcpRmq.query(mid + 1, r) >= len) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }

    int left = lo;

    // Find the rightmost matching suffix-array rank.
    lo = r;
    hi = n - 1;

    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;

        if (lcpRmq.query(r + 1, mid) >= len) {
            lo = mid;
        } else {
            hi = mid - 1;
        }
    }

    int right = lo;

    // Find the earliest text position in this interval.
    int earliestStart = suffixPosRmq.query(left, right);

    // Its complete copied substring must end no later
    // than the current construction position.
    return earliestStart <= pos - len;
}

vector<int> longestCopyLengths(const string& s) {
    int n = (int)s.size();
    vector<int> result(n, 0);

    if (n <= 1) {
        return result;
    }

    vector<int> sa = buildSuffixArray(s);
    vector<int> rank(n);

    for (int i = 0; i < n; ++i) {
        rank[sa[i]] = i;
    }

    // Kasai's algorithm for the LCP array.
    vector<int> lcp(n, 0);
    int k = 0;

    for (int i = 0; i < n; ++i) {
        int r = rank[i];

        if (r == n - 1) {
            k = 0;
            continue;
        }

        int j = sa[r + 1];

        while (i + k < n && j + k < n &&
               s[i + k] == s[j + k]) {
            ++k;
        }

        lcp[r + 1] = k;

        if (k > 0) {
            --k;
        }
    }

    MinSparseTable lcpRmq(lcp);
    MinSparseTable suffixPosRmq(sa);

    for (int i = 1; i < n; ++i) {
        int lo = 0;
        int hi = min(i, n - i);

        // Binary-search the maximum valid copy length.
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;

            if (hasEarlierOccurrence(
                    i, mid, rank, lcpRmq, suffixPosRmq)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }

        result[i] = lo;
    }

    return result;
}

class RangeChMinPointQuery {
    static constexpr ll INF = (1LL << 62);

    int n;
    vector<ll> tag;

    void update(
        int node, int l, int r,
        int ql, int qr, ll value
    ) {
        if (ql <= l && r <= qr) {
            tag[node] = min(tag[node], value);
            return;
        }

        int mid = l + (r - l) / 2;

        if (ql <= mid) {
            update(node * 2, l, mid, ql, qr, value);
        }

        if (qr > mid) {
            update(node * 2 + 1, mid + 1, r,
                   ql, qr, value);
        }
    }

    ll query(
        int node, int l, int r,
        int pos, ll current
    ) const {
        current = min(current, tag[node]);

        if (l == r) {
            return current;
        }

        int mid = l + (r - l) / 2;

        if (pos <= mid) {
            return query(node * 2, l, mid, pos, current);
        }

        return query(node * 2 + 1, mid + 1, r,
                     pos, current);
    }

public:
    explicit RangeChMinPointQuery(int n)
        : n(n), tag(4 * n, INF) {}

    void update(int l, int r, ll value) {
        if (l <= r) {
            update(1, 0, n - 1, l, r, value);
        }
    }

    ll query(int pos) const {
        return query(1, 0, n - 1, pos, INF);
    }
};

int buildString(int a, int b, string s) {
    int n = (int)s.size();

    vector<int> longest = longestCopyLengths(s);

    // dp[i] = minimum cost to build the first i characters.
    // Store range minimum updates and query individual positions.
    RangeChMinPointQuery dp(n + 1);
    dp.update(0, 0, 0);

    for (int i = 0; i < n; ++i) {
        ll current = dp.query(i);

        // Append one character.
        dp.update(i + 1, i + 1, current + a);

        // Copy any valid length from 1 through longest[i].
        if (longest[i] > 0) {
            dp.update(
                i + 1,
                i + longest[i],
                current + b
            );
        }
    }

    return (int)dp.query(n);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, a, b;
        string s;

        cin >> n >> a >> b >> s;

        cout << buildString(a, b, s) << '\n';
    }

    return 0;
}
