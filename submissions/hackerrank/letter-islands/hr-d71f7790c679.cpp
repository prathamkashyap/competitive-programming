
#include <algorithm>
#include <array>
#include <climits>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;
using ll = long long;

using GapTree = tree<
    pair<int, int>,
    null_type,
    less<pair<int, int>>,
    rb_tree_tag,
    tree_order_statistics_node_update
>;

struct State {
    array<int, 26> next{};
    int link = -1;
    int len = 0;
    int endpos = -1;
};

struct PosSet {
    set<int> positions;
    GapTree gaps;

    static int nextId;

    void addGap(int value) {
        gaps.insert({value, nextId++});
    }

    void removeGap(int value) {
        auto it = gaps.lower_bound({value, INT_MIN});

        if (it != gaps.end() && it->first == value) {
            gaps.erase(it);
        }
    }

    void insert(int x) {
        auto result = positions.insert(x);

        if (!result.second) {
            return;
        }

        auto it = result.first;
        auto after = next(it);

        bool hasPrev = it != positions.begin();
        bool hasNext = after != positions.end();

        if (hasPrev && hasNext) {
            int prv = *prev(it);
            int nxt = *after;

            removeGap(nxt - prv);
            addGap(x - prv);
            addGap(nxt - x);
        } else if (hasPrev) {
            addGap(x - *prev(it));
        } else if (hasNext) {
            addGap(*after - x);
        }
    }

    int size() const {
        return (int)positions.size();
    }

    // k = 1 means the largest gap.
    // k <= 0 returns an upper sentinel.
    // k beyond the number of gaps returns a lower sentinel.
    int kthLargestGap(int k, int n) const {
        if (k <= 0) {
            return n + 1;
        }

        if (k > (int)gaps.size()) {
            return 0;
        }

        auto it = gaps.find_by_order(
            (int)gaps.size() - k
        );

        return it->first;
    }

    void swapWith(PosSet& other) {
        positions.swap(other.positions);
        gaps.swap(other.gaps);
    }
};

int PosSet::nextId = 0;

long long letterIslands(string s, int k) {
    int n = (int)s.size();

    PosSet::nextId = 0;

    // Build the suffix automaton.
    vector<State> sam;
    sam.reserve(2 * n + 1);
    sam.emplace_back();

    int last = 0;

    for (int i = 0; i < n; ++i) {
        int c = s[i] - 'a';

        int cur = (int)sam.size();
        sam.emplace_back();

        sam[cur].len = sam[last].len + 1;
        sam[cur].endpos = i + 1;

        int p = last;

        while (p != -1 && sam[p].next[c] == 0) {
            sam[p].next[c] = cur;
            p = sam[p].link;
        }

        if (p == -1) {
            sam[cur].link = 0;
        } else {
            int q = sam[p].next[c];

            if (sam[p].len + 1 == sam[q].len) {
                sam[cur].link = q;
            } else {
                int clone = (int)sam.size();
                sam.push_back(sam[q]);

                sam[clone].len = sam[p].len + 1;
                sam[clone].endpos = -1;

                while (p != -1 && sam[p].next[c] == q) {
                    sam[p].next[c] = clone;
                    p = sam[p].link;
                }

                sam[q].link = clone;
                sam[cur].link = clone;
            }
        }

        last = cur;
    }

    int sz = (int)sam.size();

    vector<int> order(sz - 1);

    for (int i = 1; i < sz; ++i) {
        order[i - 1] = i;
    }

    sort(order.begin(), order.end(),
         [&](int a, int b) {
             return sam[a].len < sam[b].len;
         });

    vector<PosSet> sets(sz);
    long long answer = 0;

    // Process states in descending length.
    // This processes suffix-link children before their parents.
    for (int oi = (int)order.size() - 1; oi >= 0; --oi) {
        int u = order[oi];

        if (sam[u].endpos != -1) {
            sets[u].insert(sam[u].endpos);
        }

        int parent = sam[u].link;

        // Every distinct substring represented by state u
        // has a length in this interval.
        int lowLen = sam[parent].len + 1;
        int highLen = sam[u].len;

        // An occurrence gap greater than substring length
        // separates two islands.
        int upperBoundary =
            sets[u].kthLargestGap(k - 1, n);

        int lowerBoundary =
            sets[u].kthLargestGap(k, n);

        int L = max(lowLen, lowerBoundary);
        int R = min(highLen, upperBoundary - 1);

        if (L <= R) {
            answer += R - L + 1LL;
        }

        // Small-to-large merge of occurrence positions.
        if (sets[parent].size() < sets[u].size()) {
            sets[parent].swapWith(sets[u]);
        }

        for (int x : sets[u].positions) {
            sets[parent].insert(x);
        }
    }

    return answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int k;

    cin >> s >> k;

    cout << letterIslands(s, k) << '\n';

    return 0;
}
