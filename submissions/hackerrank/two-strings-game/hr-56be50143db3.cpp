
#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <algorithm>

using namespace std;
using ll = long long;

const ll LIMIT = 1000000000000000000LL;

ll cappedAdd(ll a, ll b) {
    return (a >= LIMIT - b) ? LIMIT : a + b;
}

struct State {
    array<int, 26> next{};
    int len = 0;
    int link = 0;
    int grundy = 0;
};

class SuffixAutomaton {
public:
    vector<State> st;
    vector<int> order;
    int nodes = 1;
    int last = 1;

    explicit SuffixAutomaton(int n) {
        st.reserve(2 * n + 3);
        st.emplace_back(); // State 0: missing transition
        st.emplace_back(); // State 1: root
    }

    void extend(int c) {
        int cur = ++nodes;
        st.emplace_back();
        st[cur].len = st[last].len + 1;

        int p = last;

        while (p != 0 && st[p].next[c] == 0) {
            st[p].next[c] = cur;
            p = st[p].link;
        }

        if (p == 0) {
            st[cur].link = 1;
        } else {
            int q = st[p].next[c];

            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = ++nodes;
                st.emplace_back();
                st[clone] = st[q];
                st[clone].len = st[p].len + 1;

                while (p != 0 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }

                st[q].link = st[cur].link = clone;
            }
        }

        last = cur;
    }

    void prepareOrder() {
        order.resize(nodes);

        for (int i = 1; i <= nodes; ++i) {
            order[i - 1] = i;
        }

        sort(order.begin(), order.end(),
             [&](int a, int b) {
                 return st[a].len < st[b].len;
             });
    }

    void calculateGrundy() {
        for (int i = nodes - 1; i >= 0; --i) {
            int u = order[i];
            array<bool, 27> used{};

            for (int c = 0; c < 26; ++c) {
                int v = st[u].next[c];

                if (v != 0) {
                    used[st[v].grundy] = true;
                }
            }

            int g = 0;

            while (used[g]) {
                ++g;
            }

            st[u].grundy = g;
        }
    }

    void calculateAllStringCounts(
        vector<ll>& dp,
        vector<ll>& ways,
        array<ll, 27>& grundySum
    ) const {
        dp.assign(nodes + 1, 0);
        ways.assign(nodes + 1, 0);

        // dp[u]: number of distinct continuations from state u,
        // including the empty continuation.
        for (int i = nodes - 1; i >= 0; --i) {
            int u = order[i];
            dp[u] = 1;

            for (int c = 0; c < 26; ++c) {
                int v = st[u].next[c];

                if (v != 0) {
                    dp[u] += dp[v];
                }
            }
        }

        // Count distinct strings ending at each state.
        ways[1] = 1; // Empty string.

        for (int u : order) {
            for (int c = 0; c < 26; ++c) {
                int v = st[u].next[c];

                if (v != 0) {
                    ways[v] += ways[u];
                }
            }
        }

        grundySum.fill(0);

        for (int u = 1; u <= nodes; ++u) {
            grundySum[st[u].grundy] += ways[u];
        }
    }

    // Count continuations whose final Grundy value differs
    // from 'bad', including the current string when eligible.
    void calculateFilteredCounts(int bad, vector<ll>& dp) const {
        dp.assign(nodes + 1, 0);

        for (int i = nodes - 1; i >= 0; --i) {
            int u = order[i];
            dp[u] = (st[u].grundy != bad) ? 1 : 0;

            for (int c = 0; c < 26; ++c) {
                int v = st[u].next[c];

                if (v != 0) {
                    dp[u] = cappedAdd(dp[u], dp[v]);
                }
            }
        }
    }
};

bool twoStringsGame(
    ll k,
    const string& a,
    const string& b,
    string& answerA,
    string& answerB
) {
    SuffixAutomaton sa((int)a.size());
    SuffixAutomaton sb((int)b.size());

    for (char ch : a) {
        sa.extend(ch - 'a');
    }

    for (char ch : b) {
        sb.extend(ch - 'a');
    }

    sa.prepareOrder();
    sb.prepareOrder();

    sa.calculateGrundy();
    sb.calculateGrundy();

    vector<ll> dpB, waysB;
    array<ll, 27> grundySum{};

    sb.calculateAllStringCounts(dpB, waysB, grundySum);

    // Total distinct substrings of B, including the empty string.
    ll totalB = dpB[1];

    vector<ll>().swap(dpB);
    vector<ll>().swap(waysB);

    // Count winning pairs below every state of A.
    vector<ll> dpA(sa.nodes + 1, 0);

    for (int i = sa.nodes - 1; i >= 0; --i) {
        int u = sa.order[i];

        dpA[u] = totalB - grundySum[sa.st[u].grundy];

        for (int c = 0; c < 26; ++c) {
            int v = sa.st[u].next[c];

            if (v != 0) {
                dpA[u] = cappedAdd(dpA[u], dpA[v]);
            }
        }
    }

    if (k > dpA[1]) {
        return false;
    }

    // Recover the K-th winning substring of A.
    int cur = 1;
    answerA.clear();

    while (true) {
        ll here =
            totalB - grundySum[sa.st[cur].grundy];

        // The current string precedes all its extensions.
        if (k <= here) {
            break;
        }

        k -= here;
        bool moved = false;

        for (int c = 0; c < 26; ++c) {
            int v = sa.st[cur].next[c];

            if (v == 0) {
                continue;
            }

            if (k > dpA[v]) {
                k -= dpA[v];
            } else {
                answerA.push_back(char('a' + c));
                cur = v;
                moved = true;
                break;
            }
        }

        if (!moved) {
            return false;
        }
    }

    // Fix A's Grundy value and count compatible B strings.
    int bad = sa.st[cur].grundy;
    vector<ll> dpFiltered;

    sb.calculateFilteredCounts(bad, dpFiltered);

    // Recover the K-th compatible substring of B.
    cur = 1;
    answerB.clear();

    while (true) {
        if (sb.st[cur].grundy != bad) {
            --k;

            if (k == 0) {
                break;
            }
        }

        bool moved = false;

        for (int c = 0; c < 26; ++c) {
            int v = sb.st[cur].next[c];

            if (v == 0) {
                continue;
            }

            if (k > dpFiltered[v]) {
                k -= dpFiltered[v];
            } else {
                answerB.push_back(char('a' + c));
                cur = v;
                moved = true;
                break;
            }
        }

        if (!moved) {
            return false;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    ll k;

    cin >> n >> m >> k;

    string a, b;
    cin >> a >> b;

    string answerA, answerB;

    if (!twoStringsGame(k, a, b, answerA, answerB)) {
        cout << "no solution\n";
    } else {
        cout << answerA << '\n';
        cout << answerB << '\n';
    }

    return 0;
}
