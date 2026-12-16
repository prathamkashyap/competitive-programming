
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const int MAXA = 1000000;
const int NEG = -1000000000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> spf(MAXA + 1);

    for (int i = 2; i <= MAXA; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;

            if (1LL * i * i <= MAXA) {
                for (int j = i * i; j <= MAXA; j += i) {
                    if (spf[j] == 0)
                        spf[j] = i;
                }
            }
        }
    }

    int n, k;
    cin >> n >> k;

    vector<vector<int>> adj(n);

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> a(n);
    vector<vector<int>> fac(n);

    for (int i = 0; i < n; ++i) {
        cin >> a[i];

        int x = a[i];

        while (x > 1) {
            int p = spf[x];
            fac[i].push_back(p);

            while (x % p == 0)
                x /= p;
        }
    }

    vector<int> par(n, -1), order;
    order.reserve(n);

    par[0] = 0;
    order.push_back(0);

    for (int i = 0; i < n; ++i) {
        int u = order[i];

        for (int v : adj[u]) {
            if (v == par[u])
                continue;

            par[v] = u;
            order.push_back(v);
        }
    }

    vector<vector<int>> dp(n), ext(n);

    int ans = 0;

    for (int z = n - 1; z >= 0; --z) {
        int u = order[z];

        int cu = (int)fac[u].size();
        int su = 1 + (k - 1) * cu;

        dp[u].assign(su, NEG);
        ext[u].assign(su, NEG);

        ext[u][0] = 0;

        if (k == 1) {
            if (a[u] > 1)
                dp[u][0] = 1;
        } else {
            for (int j = 0; j < cu; ++j)
                dp[u][1 + j] = 1;
        }

        for (int v : adj[u]) {
            if (par[v] != u)
                continue;

            int cv = (int)fac[v].size();
            int sv = 1 + (k - 1) * cv;

            int toV[8], toU[8];

            fill(toV, toV + 8, -1);
            fill(toU, toU + 8, -1);

            int i = 0, j = 0;

            while (i < cu && j < cv) {
                if (fac[u][i] == fac[v][j]) {
                    toV[i] = j;
                    toU[j] = i;
                    ++i;
                    ++j;
                } else if (fac[u][i] < fac[v][j]) {
                    ++i;
                } else {
                    ++j;
                }
            }

            for (int s = 0; s < su; ++s) {
                int best = NEG;

                if (s == 0) {
                    if (k == 1) {
                        if (a[v] > 1 && ext[v][0] != NEG)
                            best = 1 + ext[v][0];
                    } else {
                        for (int j = 0; j < cv; ++j) {
                            int t = 1 + j;

                            if (ext[v][t] != NEG)
                                best = max(best, 1 + ext[v][t]);
                        }
                    }
                } else {
                    int x = s - 1;
                    int r = x / cu + 1;
                    int j = x % cu;

                    int jv = toV[j];

                    if (jv != -1) {
                        int t = (r == k - 1)
                              ? 0
                              : 1 + r * cv + jv;

                        if (ext[v][t] != NEG)
                            best = 1 + ext[v][t];
                    }
                }

                if (best != NEG) {
                    ext[u][s] = max(ext[u][s], best);

                    if (dp[u][s] != NEG)
                        ans = max(ans, dp[u][s] + best);
                }
            }

            for (int t = 0; t < sv; ++t) {
                int len = dp[v][t];

                if (len == NEG)
                    continue;

                if (t == 0) {
                    if (k == 1) {
                        if (a[u] > 1)
                            dp[u][0] = max(dp[u][0], len + 1);
                    } else {
                        for (int j = 0; j < cu; ++j) {
                            int s = 1 + j;
                            dp[u][s] = max(dp[u][s], len + 1);
                        }
                    }
                } else {
                    int x = t - 1;
                    int r = x / cv + 1;
                    int j = x % cv;

                    int ju = toU[j];

                    if (ju != -1) {
                        int s = (r == k - 1)
                              ? 0
                              : 1 + r * cu + ju;

                        dp[u][s] = max(dp[u][s], len + 1);
                    }
                }
            }
        }

        ans = max(ans, dp[u][0]);
    }

    cout << ans << '\n';

    return 0;
}
