#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> s(n), indegree(n, 0);
    vector<ll> w(n), best(n, 0), outside(n, 0);

    for (int i = 0; i < n; i++) {
        cin >> s[i];
        --s[i];
        indegree[s[i]]++;
    }

    ll ans = 0;

    for (int i = 0; i < n; i++) {
        cin >> w[i];
        ans += w[i];
        best[s[i]] = max(best[s[i]], w[i]);
    }

    queue<int> q;
    vector<bool> inCycle(n, true);

    for (int i = 0; i < n; i++) {
        ans -= best[i];

        if (indegree[i] == 0)
            q.push(i);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        inCycle[u] = false;
        int v = s[u];

        outside[v] = max(outside[v], w[u]);

        if (--indegree[v] == 0)
            q.push(v);
    }

    vector<bool> visited(n, false);

    for (int i = 0; i < n; i++) {
        if (!inCycle[i] || visited[i])
            continue;

        ll extra = LLONG_MAX;
        int u = i, len = 0;

        do {
            visited[u] = true;

            int v = s[u];
            extra = min(extra, best[v] - outside[v]);

            len++;
            u = v;
        } while (u != i);

        if (len == n) {
            cout << 0 << '\n';
            return 0;
        }

        ans += extra;
    }

    cout << ans << '\n';

    return 0;
}