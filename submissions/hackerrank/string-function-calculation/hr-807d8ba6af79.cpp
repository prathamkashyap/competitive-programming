#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <utility>

using namespace std;
using ll = long long;

vector<int> buildSuffixArray(const string& s) {
    string t = s + '$';
    int n = (int)t.size();

    vector<int> p(n), c(n);
    vector<int> cnt(max(256, n), 0);

    for (char ch : t) {
        cnt[(unsigned char)ch]++;
    }

    for (int i = 1; i < (int)cnt.size(); i++) {
        cnt[i] += cnt[i - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        p[--cnt[(unsigned char)t[i]]] = i;
    }

    int classes = 1;
    c[p[0]] = 0;

    for (int i = 1; i < n; i++) {
        if (t[p[i]] != t[p[i - 1]]) {
            classes++;
        }
        c[p[i]] = classes - 1;
    }

    for (int len = 1; len < n; len *= 2) {
        vector<int> pn(n);

        for (int i = 0; i < n; i++) {
            pn[i] = p[i] - len;
            if (pn[i] < 0) {
                pn[i] += n;
            }
        }

        cnt.assign(classes, 0);

        for (int i = 0; i < n; i++) {
            cnt[c[pn[i]]]++;
        }

        for (int i = 1; i < classes; i++) {
            cnt[i] += cnt[i - 1];
        }

        for (int i = n - 1; i >= 0; i--) {
            p[--cnt[c[pn[i]]]] = pn[i];
        }

        vector<int> cn(n);
        cn[p[0]] = 0;
        int newClasses = 1;

        for (int i = 1; i < n; i++) {
            pair<int, int> prev = {
                c[p[i - 1]],
                c[(p[i - 1] + len) % n]
            };

            pair<int, int> curr = {
                c[p[i]],
                c[(p[i] + len) % n]
            };

            if (curr != prev) {
                newClasses++;
            }

            cn[p[i]] = newClasses - 1;
        }

        c.swap(cn);
        classes = newClasses;

        if (classes == n) {
            break;
        }
    }

    // The first suffix is the added '$' sentinel.
    return vector<int>(p.begin() + 1, p.end());
}

ll stringFunction(string s) {
    int n = (int)s.size();

    if (n == 0) {
        return 0;
    }

    vector<int> sa = buildSuffixArray(s);

    // Build the inverse suffix array.
    vector<int> rank(n);

    for (int i = 0; i < n; i++) {
        rank[sa[i]] = i;
    }

    // Kasai's algorithm: lcp[i] is the LCP of
    // suffixes sa[i - 1] and sa[i].
    vector<int> lcp(n, 0);
    int k = 0;

    for (int i = 0; i < n; i++) {
        int r = rank[i];

        if (r == n - 1) {
            k = 0;
            continue;
        }

        int j = sa[r + 1];

        while (i + k < n && j + k < n &&
               s[i + k] == s[j + k]) {
            k++;
        }

        lcp[r + 1] = k;

        if (k > 0) {
            k--;
        }
    }

    // Every substring occurs at least once;
    // the whole string contributes n * 1.
    ll ans = n;

    // Monotonic stack of {LCP height, first LCP index}.
    vector<pair<int, int>> st;

    for (int i = 1; i <= n; i++) {
        int h = (i < n ? lcp[i] : 0);
        int start = i;

        while (!st.empty() && st.back().first > h) {
            int height = st.back().first;
            int left = st.back().second;
            st.pop_back();

            // LCP bars [left, i - 1] cover
            // (i - left + 1) suffixes.
            ll occurrences = i - left + 1LL;
            ans = max(ans, 1LL * height * occurrences);

            start = left;
        }

        if (h > 0 &&
            (st.empty() || st.back().first < h)) {
            st.push_back({h, start});
        }
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    cout << stringFunction(s) << '\n';

    return 0;
}
