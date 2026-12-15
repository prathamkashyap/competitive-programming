
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
using ll = long long;

vector<int> buildSuffixArray(const string& s) {
    string t = s;
    t.push_back('\0');

    int n = (int)t.size();
    vector<int> sa(n), rank(n);
    vector<int> cnt(max(256, n), 0);

    for (unsigned char ch : t) {
        cnt[ch]++;
    }

    for (int i = 1; i < (int)cnt.size(); i++) {
        cnt[i] += cnt[i - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        sa[--cnt[(unsigned char)t[i]]] = i;
    }

    int classes = 1;
    rank[sa[0]] = 0;

    for (int i = 1; i < n; i++) {
        if (t[sa[i]] != t[sa[i - 1]]) {
            classes++;
        }
        rank[sa[i]] = classes - 1;
    }

    for (int len = 1; len < n; len *= 2) {
        vector<int> shifted(n);

        for (int i = 0; i < n; i++) {
            shifted[i] = sa[i] - len;
            if (shifted[i] < 0) {
                shifted[i] += n;
            }
        }

        cnt.assign(classes, 0);

        for (int i = 0; i < n; i++) {
            cnt[rank[shifted[i]]]++;
        }

        for (int i = 1; i < classes; i++) {
            cnt[i] += cnt[i - 1];
        }

        for (int i = n - 1; i >= 0; i--) {
            sa[--cnt[rank[shifted[i]]]] = shifted[i];
        }

        vector<int> newRank(n);
        newRank[sa[0]] = 0;
        int newClasses = 1;

        for (int i = 1; i < n; i++) {
            pair<int, int> prev = {
                rank[sa[i - 1]],
                rank[(sa[i - 1] + len) % n]
            };

            pair<int, int> curr = {
                rank[sa[i]],
                rank[(sa[i] + len) % n]
            };

            if (curr != prev) {
                newClasses++;
            }

            newRank[sa[i]] = newClasses - 1;
        }

        rank.swap(newRank);
        classes = newClasses;

        if (classes == n) {
            break;
        }
    }

    // Remove the suffix consisting only of the sentinel.
    sa.erase(sa.begin());
    return sa;
}

string ashtonString(string s, ll k) {
    int n = (int)s.size();

    vector<int> sa = buildSuffixArray(s);
    vector<int> rank(n);

    for (int i = 0; i < n; i++) {
        rank[sa[i]] = i;
    }

    // Kasai's algorithm: lcp[i] is the LCP of sa[i]
    // and the preceding suffix sa[i - 1].
    vector<int> lcp(n, 0);
    int matched = 0;

    for (int i = 0; i < n; i++) {
        int r = rank[i];

        if (r == 0) {
            matched = 0;
            continue;
        }

        int j = sa[r - 1];

        while (i + matched < n &&
               j + matched < n &&
               s[i + matched] == s[j + matched]) {
            matched++;
        }

        lcp[r] = matched;

        if (matched > 0) {
            matched--;
        }
    }

    // Convert k to zero-based indexing.
    k--;

    auto tri = [](ll x) -> ll {
        return x * (x + 1) / 2;
    };

    for (int i = 0; i < n; i++) {
        int start = sa[i];
        int suffixLength = n - start;
        int common = lcp[i];

        // New distinct prefixes have lengths
        // common + 1 through suffixLength.
        ll block = tri(suffixLength) - tri(common);

        if (k >= block) {
            k -= block;
            continue;
        }

        // Find the substring length containing k.
        int low = common + 1;
        int high = suffixLength;

        while (low < high) {
            int mid = low + (high - low) / 2;

            ll charsThroughMid = tri(mid) - tri(common);

            if (charsThroughMid > k) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        int length = low;

        // Characters contributed by shorter prefixes.
        ll before = tri(length - 1) - tri(common);
        int offset = (int)(k - before);

        return string(1, s[start + offset]);
    }

    return "";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string s;
        ll k;

        cin >> s >> k;
        cout << ashtonString(s, k) << '\n';
    }

    return 0;
}
