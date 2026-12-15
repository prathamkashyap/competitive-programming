#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MOD = 1000000007;

struct State {
    int len = 0;
    int link = -1;
    int next[26] = {};
    int cnt = 0;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();

    vector<ll> fact(n + 1, 1);

    for (int i = 1; i <= n; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    vector<State> st(2 * n);
    int sz = 1;
    int last = 0;

    for (char ch : s) {
        int c = ch - 'a';
        int cur = sz++;

        st[cur].len = st[last].len + 1;
        st[cur].cnt = 1;

        int p = last;

        while (p != -1 && st[p].next[c] == 0) {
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
                int clone = sz++;

                st[clone] = st[q];
                st[clone].len = st[p].len + 1;
                st[clone].cnt = 0;

                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }

                st[q].link = clone;
                st[cur].link = clone;
            }
        }

        last = cur;
    }

    vector<int> countLen(n + 1, 0);
    vector<int> order(sz);

    for (int i = 0; i < sz; i++) {
        countLen[st[i].len]++;
    }

    for (int i = 1; i <= n; i++) {
        countLen[i] += countLen[i - 1];
    }

    for (int i = sz - 1; i >= 0; i--) {
        order[--countLen[st[i].len]] = i;
    }

    for (int i = sz - 1; i > 0; i--) {
        int v = order[i];
        int p = st[v].link;

        if (p != -1) {
            st[p].cnt += st[v].cnt;
        }
    }

    ll ans = 0;

    for (int v = 1; v < sz; v++) {
        int distinct = st[v].len - st[st[v].link].len;

        ans = (ans + 1LL * distinct * fact[st[v].cnt]) % MOD;
    }

    cout << ans << '\n';

    return 0;
}