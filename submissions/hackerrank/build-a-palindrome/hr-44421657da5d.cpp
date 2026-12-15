#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <algorithm>
#include <queue>
#include <utility>

using namespace std;

struct State {
    array<int, 26> next;
    int link, len;

    State() : link(-1), len(0) {
        next.fill(-1);
    }
};

class SuffixAutomaton {
    vector<State> st;
    int last;

public:
    explicit SuffixAutomaton(const string& s) {
        st.reserve(2 * s.size() + 1);
        st.emplace_back();
        last = 0;

        for (char ch : s) {
            extend(ch - 'a');
        }
    }

    void extend(int c) {
        int cur = (int)st.size();
        st.emplace_back();

        st[cur].len = st[last].len + 1;
        int p = last;

        while (p != -1 && st[p].next[c] == -1) {
            st[p].next[c] = cur;
            p = st[p].link;
        }

        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];

            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = (int)st.size();
                st.push_back(st[q]);
                st[clone].len = st[p].len + 1;

                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }

                st[q].link = st[cur].link = clone;
            }
        }

        last = cur;
    }

    // For each position, find the longest suffix ending
    // there that occurs as a substring of the automaton's string.
    vector<int> longestEnding(const string& text) const {
        vector<int> res;
        res.reserve(text.size());

        int v = 0, len = 0;

        for (char ch : text) {
            int c = ch - 'a';

            while (v != 0 && st[v].next[c] == -1) {
                v = st[v].link;
                len = st[v].len;
            }

            if (st[v].next[c] != -1) {
                v = st[v].next[c];
                ++len;
            } else {
                v = 0;
                len = 0;
            }

            res.push_back(len);
        }

        return res;
    }
};

// Returns the longest palindromic substring starting
// at every position of s.
vector<int> longestPalindromeStarting(const string& s) {
    int n = (int)s.size();

    vector<int> d1(n), d2(n);

    // Odd-length palindromes.
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r)
                    ? 1
                    : min(d1[l + r - i], r - i + 1);

        while (i - k >= 0 && i + k < n &&
               s[i - k] == s[i + k]) {
            ++k;
        }

        d1[i] = k;

        if (i + k - 1 > r) {
            l = i - k + 1;
            r = i + k - 1;
        }
    }

    // Even-length palindromes.
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r)
                    ? 0
                    : min(d2[l + r - i + 1], r - i + 1);

        while (i - k - 1 >= 0 && i + k < n &&
               s[i - k - 1] == s[i + k]) {
            ++k;
        }

        d2[i] = k;

        if (i + k - 1 > r) {
            l = i - k;
            r = i + k - 1;
        }
    }

    vector<vector<int>> oddAtLeft(n), evenAtLeft(n);

    for (int c = 0; c < n; ++c) {
        oddAtLeft[c - d1[c] + 1].push_back(c);

        if (d2[c] > 0) {
            evenAtLeft[c - d2[c]].push_back(c);
        }
    }

    priority_queue<int> odd, even;
    vector<int> ans(n, 1);

    for (int p = 0; p < n; ++p) {
        for (int c : oddAtLeft[p]) {
            odd.push(c);
        }

        while (!odd.empty() && odd.top() < p) {
            odd.pop();
        }

        int bestOdd = 2 * (odd.top() - p) + 1;

        for (int c : evenAtLeft[p]) {
            even.push(c);
        }

        while (!even.empty() && even.top() <= p) {
            even.pop();
        }

        int bestEven = even.empty()
                           ? 0
                           : 2 * (even.top() - p);

        ans[p] = max(bestOdd, bestEven);
    }

    return ans;
}

struct Piece {
    int source, start, len;
};

struct Candidate {
    Piece a, b;
    int len;
    bool valid = false;
};

struct HashPair {
    long long x, y;

    bool operator==(const HashPair& other) const {
        return x == other.x && y == other.y;
    }
};

class Hashing {
    static constexpr long long M1 = 1000000007LL;
    static constexpr long long M2 = 1000000009LL;
    static constexpr long long BASE = 911382323LL;

    vector<string> src;
    vector<vector<long long>> h1, h2;
    vector<long long> p1, p2;

public:
    explicit Hashing(vector<string> strings)
        : src(std::move(strings)) {
        int maxn = 0;

        for (const auto& s : src) {
            maxn = max(maxn, (int)s.size());
        }

        p1.assign(maxn + 1, 1);
        p2.assign(maxn + 1, 1);

        for (int i = 1; i <= maxn; ++i) {
            p1[i] = p1[i - 1] * BASE % M1;
            p2[i] = p2[i - 1] * BASE % M2;
        }

        h1.resize(src.size());
        h2.resize(src.size());

        for (int z = 0; z < (int)src.size(); ++z) {
            int n = (int)src[z].size();

            h1[z].assign(n + 1, 0);
            h2[z].assign(n + 1, 0);

            for (int i = 0; i < n; ++i) {
                int v = (unsigned char)src[z][i] + 1;

                h1[z][i + 1] =
                    (h1[z][i] * BASE + v) % M1;

                h2[z][i + 1] =
                    (h2[z][i] * BASE + v) % M2;
            }
        }
    }

    HashPair sub(int id, int l, int len) const {
        int r = l + len;

        long long x =
            (h1[id][r] - h1[id][l] * p1[len] % M1 + M1)
            % M1;

        long long y =
            (h2[id][r] - h2[id][l] * p2[len] % M2 + M2)
            % M2;

        return {x, y};
    }

    HashPair concat(HashPair a, HashPair b, int bLen) const {
        return {
            (a.x * p1[bLen] + b.x) % M1,
            (a.y * p2[bLen] + b.y) % M2
        };
    }

    HashPair prefix(const Candidate& c, int len) const {
        if (len <= c.a.len) {
            return sub(c.a.source, c.a.start, len);
        }

        HashPair x = sub(c.a.source, c.a.start, c.a.len);

        HashPair y = sub(
            c.b.source,
            c.b.start,
            len - c.a.len
        );

        return concat(x, y, len - c.a.len);
    }

    char charAt(const Candidate& c, int i) const {
        if (i < c.a.len) {
            return src[c.a.source][c.a.start + i];
        }

        return src[c.b.source][c.b.start + i - c.a.len];
    }

    // Called for candidates having equal lengths.
    bool lexLess(const Candidate& a, const Candidate& b) const {
        int lo = 0, hi = a.len;

        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;

            if (prefix(a, mid) == prefix(b, mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }

        if (lo == a.len) {
            return false;
        }

        return charAt(a, lo) < charAt(b, lo);
    }

    string materialize(const Candidate& c) const {
        return src[c.a.source].substr(c.a.start, c.a.len) +
               src[c.b.source].substr(c.b.start, c.b.len);
    }
};

string buildPalindrome(const string& a, const string& b) {
    int n = (int)a.size();
    int m = (int)b.size();

    string ra(a.rbegin(), a.rend());
    string rb(b.rbegin(), b.rend());

    // Source IDs: 0 = a, 1 = reverse(a),
    //             2 = b, 3 = reverse(b).
    Hashing hashing({a, ra, b, rb});

    Candidate best;

    auto consider = [&](const Candidate& c) {
        if (!best.valid ||
            c.len > best.len ||
            (c.len == best.len && hashing.lexLess(c, best))) {
            best = c;
            best.valid = true;
        }
    };

    vector<int> palA = longestPalindromeStarting(a);
    vector<int> palRB = longestPalindromeStarting(rb);

    // Case 1: substring from a is at least as long
    // as the substring from b.
    // Candidate = chunk + palindrome + reverse(chunk).
    vector<int> matchA = SuffixAutomaton(rb).longestEnding(a);

    for (int p = 0; p <= n; ++p) {
        int k = (p == 0) ? 0 : matchA[p - 1];
        int z = (p == n) ? 0 : palA[p];

        if (k == 0) {
            continue;
        }

        int start = p - k;

        Candidate c;
        c.a = {0, start, k + z};
        c.b = {1, n - p, k};
        c.len = 2 * k + z;
        c.valid = true;

        consider(c);
    }

    // Case 2: substring from b is longer.
    // The reversed chunk occurs in a, while the
    // preceding part of b is a palindrome.
    vector<int> matchRB = SuffixAutomaton(a).longestEnding(rb);

    for (int p = 0; p < m; ++p) {
        int j = m - p - 1;
        int k = matchRB[j];

        if (k == 0) {
            continue;
        }

        int z = (p == 0) ? 0 : palRB[m - p];

        Candidate c;
        c.a = {3, m - p - k, k};
        c.b = {2, p - z, z + k};
        c.len = 2 * k + z;
        c.valid = true;

        consider(c);
    }

    if (!best.valid) {
        return "-1";
    }

    return hashing.materialize(best);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        string a, b;
        cin >> a >> b;

        cout << buildPalindrome(a, b) << '\n';
    }

    return 0;
}
