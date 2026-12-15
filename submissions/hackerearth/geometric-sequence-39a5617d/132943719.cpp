#include <bits/stdc++.h>
using namespace std;

const int MAXV = 100000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    int mx = 0;

    for (int& x : a) {
        cin >> x;
        mx = max(mx, abs(x));
    }

    vector<vector<int>> divisors(mx + 1);

    for (int k = 1; k <= mx; k++) {
        for (int v = k; v <= mx; v += k) {
            divisors[v].push_back(k);
        }
    }

    vector<vector<array<int, 4>>> dp(mx + 1);

    for (int v = 1; v <= mx; v++) {
        dp[v].resize(divisors[v].size(), {0, 0, 0, 0});
    }

    vector<array<int, 2>> seen(mx + 1, {0, 0});

    int ans = 1;
    int zeros = 0;
    bool hasNonZero = false;

    for (int x : a) {
        if (x == 0) {
            zeros++;
            ans = max(ans, zeros + (int)hasNonZero);
            continue;
        }

        hasNonZero = true;

        int v = abs(x);
        int sign = x < 0;

        for (int i = 0; i < (int)divisors[v].size(); i++) {
            int k = divisors[v][i];
            int p = v / k;

            int idx = -1;

            if (p % k == 0) {
                idx = lower_bound(divisors[p].begin(),
                                  divisors[p].end(), k)
                      - divisors[p].begin();
            }

            for (int neg = 0; neg < 2; neg++) {
                int prevSign = sign ^ neg;
                int len = 1;

                if (seen[p][prevSign]) {
                    len = 2;

                    if (idx != -1) {
                        len = max(len,
                            dp[p][idx][2 * neg + prevSign] + 1);
                    }
                }

                int& cur = dp[v][i][2 * neg + sign];
                cur = max(cur, len);
                ans = max(ans, cur);
            }
        }

        seen[v][sign]++;
    }

    cout << ans << '\n';

    return 0;
}