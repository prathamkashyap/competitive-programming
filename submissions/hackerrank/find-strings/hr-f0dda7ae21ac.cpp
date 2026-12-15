#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;
using ll = long long;

vector<int> buildSuffixArray(const vector<int>& s) {
    int n = (int)s.size();

    vector<int> sa(n), cls(n);
    vector<int> cnt(max(n, 28), 0);

    for (int x : s) {
        cnt[x]++;
    }

    for (int i = 1; i < (int)cnt.size(); ++i) {
        cnt[i] += cnt[i - 1];
    }

    for (int i = n - 1; i >= 0; --i) {
        sa[--cnt[s[i]]] = i;
    }

    int classes = 1;
    cls[sa[0]] = 0;

    for (int i = 1; i < n; ++i) {
        if (s[sa[i]] != s[sa[i - 1]]) {
            ++classes;
        }
        cls[sa[i]] = classes - 1;
    }

    vector<int> shifted(n), nextCls(n);

    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; ++i) {
            shifted[i] = sa[i] - len;

            if (shifted[i] < 0) {
                shifted[i] += n;
            }
        }

        cnt.assign(classes, 0);

        for (int i = 0; i < n; ++i) {
            cnt[cls[shifted[i]]]++;
        }

        for (int i = 1; i < classes; ++i) {
            cnt[i] += cnt[i - 1];
        }

        for (int i = n - 1; i >= 0; --i) {
            sa[--cnt[cls[shifted[i]]]] = shifted[i];
        }

        nextCls[sa[0]] = 0;
        int newClasses = 1;

        for (int i = 1; i < n; ++i) {
            pair<int, int> prev = {
                cls[sa[i - 1]],
                cls[(sa[i - 1] + len) % n]
            };

            pair<int, int> cur = {
                cls[sa[i]],
                cls[(sa[i] + len) % n]
            };

            if (cur != prev) {
                ++newClasses;
            }

            nextCls[sa[i]] = newClasses - 1;
        }

        cls.swap(nextCls);
        classes = newClasses;

        if (classes == n) {
            break;
        }
    }

    return sa;
}

vector<int> buildLCP(const vector<int>& s,
                     const vector<int>& sa) {
    int n = (int)s.size();

    vector<int> rank(n), lcp(n, 0);

    for (int i = 0; i < n; ++i) {
        rank[sa[i]] = i;
    }

    int matched = 0;

    for (int i = 0; i < n; ++i) {
        int r = rank[i];

        if (r == 0) {
            matched = 0;
            continue;
        }

        int j = sa[r - 1];

        while (i + matched < n &&
               j + matched < n &&
               s[i + matched] == s[j + matched]) {
            ++matched;
        }

        lcp[r] = matched;

        if (matched > 0) {
            --matched;
        }
    }

    return lcp;
}

struct Block {
    int pos;
    int common;
    ll before;
    ll through;
};

vector<string> findStrings(vector<string> w,
                           vector<int> queries) {
    vector<int> text, owner, offset, remaining;

    size_t total = 1;

    for (const string& s : w) {
        total += s.size() + 1;
    }

    text.reserve(total);
    owner.reserve(total);
    offset.reserve(total);
    remaining.reserve(total);

    // Encode letters as 2..27 and separators as 1.
    // The unique terminal sentinel is 0.
    for (int id = 0; id < (int)w.size(); ++id) {
        int len = (int)w[id].size();

        for (int j = 0; j < len; ++j) {
            text.push_back(w[id][j] - 'a' + 2);
            owner.push_back(id);
            offset.push_back(j);
            remaining.push_back(len - j);
        }

        text.push_back(1);
        owner.push_back(-1);
        offset.push_back(-1);
        remaining.push_back(0);
    }

    text.push_back(0);
    owner.push_back(-1);
    offset.push_back(-1);
    remaining.push_back(0);

    vector<int> sa = buildSuffixArray(text);
    vector<int> lcp = buildLCP(text, sa);

    vector<Block> blocks;
    blocks.reserve(text.size());

    ll totalDistinct = 0;

    int previousPosition = -1;
    int runningMin = 1000000000;

    // Scan suffixes in lexicographical order.
    // Ignore suffixes beginning at separators or the sentinel.
    for (int r = 0; r < (int)sa.size(); ++r) {
        if (previousPosition != -1) {
            runningMin = min(runningMin, lcp[r]);
        }

        int pos = sa[r];

        if (owner[pos] == -1) {
            continue;
        }

        int common = 0;

        if (previousPosition != -1) {
            common = min(
                runningMin,
                min(remaining[pos],
                    remaining[previousPosition])
            );
        }

        // Prefixes of lengths <= common have already
        // appeared among earlier suffixes.
        ll count = remaining[pos] - common;

        if (count > 0) {
            blocks.push_back({
                pos,
                common,
                totalDistinct,
                totalDistinct + count
            });

            totalDistinct += count;
        }

        previousPosition = pos;
        runningMin = 1000000000;
    }

    vector<string> answers;
    answers.reserve(queries.size());

    for (int k : queries) {
        if (k <= 0 || (ll)k > totalDistinct) {
            answers.push_back("INVALID");
            continue;
        }

        auto it = lower_bound(
            blocks.begin(),
            blocks.end(),
            (ll)k,
            [](const Block& b, ll value) {
                return b.through < value;
            }
        );

        int length =
            it->common + (int)((ll)k - it->before);

        int pos = it->pos;
        int id = owner[pos];
        int start = offset[pos];

        answers.push_back(w[id].substr(start, length));
    }

    return answers;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<string> w(n);

    for (string& s : w) {
        cin >> s;
    }

    int q;
    cin >> q;

    vector<int> queries(q);

    for (int& k : queries) {
        cin >> k;
    }

    vector<string> result = findStrings(w, queries);

    for (const string& s : result) {
        cout << s << '\n';
    }

    return 0;
}
