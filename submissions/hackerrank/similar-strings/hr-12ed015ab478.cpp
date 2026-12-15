#include <algorithm>
#include <array>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

using namespace std;

class IndicatorLCP {
    int n, stride, m;
    vector<int> text, sa, rankPos, lcp, lg;
    vector<vector<int>> st;

    void buildSA() {
        sa.resize(m);
        vector<int> cls(m), pn(m), cn(m);
        vector<int> cnt(max(m, 4), 0);

        for (int x : text) {
            cnt[x]++;
        }

        for (int i = 1; i < (int)cnt.size(); ++i) {
            cnt[i] += cnt[i - 1];
        }

        for (int i = m - 1; i >= 0; --i) {
            sa[--cnt[text[i]]] = i;
        }

        int classes = 1;
        cls[sa[0]] = 0;

        for (int i = 1; i < m; ++i) {
            if (text[sa[i]] != text[sa[i - 1]]) {
                ++classes;
            }
            cls[sa[i]] = classes - 1;
        }

        for (int len = 1; len < m; len <<= 1) {
            for (int i = 0; i < m; ++i) {
                pn[i] = sa[i] - len;
                if (pn[i] < 0) pn[i] += m;
            }

            cnt.assign(classes, 0);

            for (int i = 0; i < m; ++i) {
                cnt[cls[pn[i]]]++;
            }

            for (int i = 1; i < classes; ++i) {
                cnt[i] += cnt[i - 1];
            }

            for (int i = m - 1; i >= 0; --i) {
                sa[--cnt[cls[pn[i]]]] = pn[i];
            }

            cn[sa[0]] = 0;
            int newClasses = 1;

            for (int i = 1; i < m; ++i) {
                pair<int, int> prev = {
                    cls[sa[i - 1]],
                    cls[(sa[i - 1] + len) % m]
                };

                pair<int, int> cur = {
                    cls[sa[i]],
                    cls[(sa[i] + len) % m]
                };

                if (cur != prev) ++newClasses;

                cn[sa[i]] = newClasses - 1;
            }

            cls.swap(cn);
            classes = newClasses;

            if (classes == m || len > m / 2) break;
        }

        rankPos.assign(m, 0);

        for (int i = 0; i < m; ++i) {
            rankPos[sa[i]] = i;
        }
    }

    void buildLCP() {
        lcp.assign(m, 0);
        int k = 0;

        for (int i = 0; i < m; ++i) {
            int r = rankPos[i];

            if (r == 0) {
                k = 0;
                continue;
            }

            int j = sa[r - 1];

            while (i + k < m && j + k < m &&
                   text[i + k] == text[j + k]) {
                ++k;
            }

            lcp[r] = k;

            if (k > 0) --k;
        }
    }

    void buildRMQ() {
        lg.assign(m + 1, 0);

        for (int i = 2; i <= m; ++i) {
            lg[i] = lg[i / 2] + 1;
        }

        int levels = lg[m] + 1;
        st.resize(levels);
        st[0] = lcp;

        for (int k = 1; k < levels; ++k) {
            int span = 1 << k;
            int half = span >> 1;

            st[k].resize(m - span + 1);

            for (int i = 0; i + span <= m; ++i) {
                st[k][i] = min(
                    st[k - 1][i],
                    st[k - 1][i + half]
                );
            }
        }
    }

public:
    explicit IndicatorLCP(const string& s, int alphabet = 10) {
        n = (int)s.size();
        stride = n + 1;

        text.reserve(alphabet * stride + 1);

        for (int c = 0; c < alphabet; ++c) {
            for (int i = 0; i < n; ++i) {
                text.push_back(s[i] - 'a' == c ? 1 : 2);
            }

            text.push_back(3);
        }

        text.push_back(0); // Unique smallest sentinel.
        m = (int)text.size();

        buildSA();
        buildLCP();
        buildRMQ();
    }

    int get(int c, int x, int d, int y) const {
        int p = c * stride + x;
        int q = d * stride + y;
        int result;

        if (p == q) {
            result = m - p;
        } else {
            int a = rankPos[p];
            int b = rankPos[q];

            if (a > b) swap(a, b);

            int left = a + 1;
            int right = b;
            int length = right - left + 1;
            int k = lg[length];

            result = min(
                st[k][left],
                st[k][right - (1 << k) + 1]
            );
        }

        return min(result, min(n - x, n - y));
    }
};

class SimilarStringsIndex {
    static constexpr int C = 10;

    int n;
    string s;

    vector<array<unsigned char, C>> order, label;
    vector<int> sa, rankSA;
    IndicatorLCP lcpIndex;

    int paramLcp(int x, int y) const {
        if (x == y) return n - x;

        int ans = min(n - x, n - y);

        for (int k = 0; k < C && ans > 0; ++k) {
            int a = order[x][k];
            int b = order[y][k];

            ans = min(ans, lcpIndex.get(a, x, b, y));
        }

        return ans;
    }

    bool suffixLess(int x, int y) const {
        if (x == y) return false;

        int common = paramLcp(x, y);
        int lenX = n - x;
        int lenY = n - y;

        if (common == min(lenX, lenY)) {
            return lenX < lenY;
        }

        int a = label[x][s[x + common] - 'a'];
        int b = label[y][s[y + common] - 'a'];

        return a < b;
    }

public:
    explicit SimilarStringsIndex(string text)
        : n((int)text.size()),
          s(move(text)),
          order(n),
          label(n),
          lcpIndex(s, C) {

        array<int, C> nextPos;
        nextPos.fill(n);

        for (int i = n - 1; i >= 0; --i) {
            nextPos[s[i] - 'a'] = i;

            array<pair<int, int>, C> tmp;

            for (int c = 0; c < C; ++c) {
                tmp[c] = {nextPos[c], c};
            }

            sort(tmp.begin(), tmp.end());

            for (int k = 0; k < C; ++k) {
                int c = tmp[k].second;
                order[i][k] = (unsigned char)c;
                label[i][c] = (unsigned char)k;
            }
        }

        sa.resize(n);
        iota(sa.begin(), sa.end(), 0);

        sort(sa.begin(), sa.end(),
             [this](int a, int b) {
                 return suffixLess(a, b);
             });

        rankSA.assign(n, 0);

        for (int i = 0; i < n; ++i) {
            rankSA[sa[i]] = i;
        }
    }

    int query(int l, int r) const {
        int length = r - l + 1;
        int idx = rankSA[l];

        int lo = 0, hi = idx;

        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;

            if (paramLcp(sa[mid], l) >= length) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }

        int left = lo;

        lo = idx;
        hi = n - 1;

        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;

            if (paramLcp(sa[mid], l) >= length) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }

        return lo - left + 1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    string s;
    cin >> s;

    SimilarStringsIndex index(s);

    while (q--) {
        int l, r;
        cin >> l >> r;

        cout << index.query(l - 1, r - 1) << '\n';
    }

    return 0;
}
