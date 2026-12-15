#include <bits/stdc++.h>
using namespace std;

const int N = 50;
const int S = 200;
const int K = 2000;
const int INF = 1000000000;

int dp[N + 2][S + 1][K + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fill(&dp[0][0][0],
         &dp[0][0][0] + (N + 2) * (S + 1) * (K + 1),
         INF);

    dp[0][0][0] = 0;
    dp[1][0][0] = 0;

    for (int i = 1; i <= N; i++) {
        for (int sum = 0; sum <= S; sum++) {
            for (int diff = 0; diff <= K; diff++) {
                if (dp[i][sum][diff] == INF)
                    continue;

                for (int x = dp[i][sum][diff]; sum + x <= S; x++) {
                    int nd = diff + x * i - sum;

                    if (nd > K)
                        break;

                    dp[i + 1][sum + x][nd] =
                        min(dp[i + 1][sum + x][nd], x);
                }
            }
        }
    }

    int q;
    cin >> q;

    while (q--) {
        int n, s, k;
        cin >> n >> s >> k;

        int offset = 0;
        int ss = s;
        int tt = k;

        while (ss >= 0 && dp[n][ss][tt] > s) {
            ss -= n;
            offset++;
        }

        if (ss < 0) {
            cout << -1 << '\n';
            continue;
        }

        vector<int> ans(n);

        bool possible = true;

        for (int i = 0; i < n; i++) {
            bool found = false;

            for (int x = 0; x <= ss; x++) {
                int ns = ss - x * (n - i);
                int nt = tt - (ss - x * (n - i));

                if (nt < 0)
                    continue;

                int add = 0;

                while (ns >= 0) {
                    if (dp[n - 1 - i][ns][nt] < INF) {
                        ans[i] = x + offset;
                        offset += add;
                        ss = ns;
                        tt = nt;
                        found = true;
                        break;
                    }

                    ns -= n - i - 1;
                    add++;
                }

                if (found)
                    break;
            }

            if (!found) {
                possible = false;
                break;
            }
        }

        if (!possible) {
            cout << -1 << '\n';
            continue;
        }

        for (int i = 0; i < n; i++) {
            if (i)
                cout << ' ';
            cout << ans[i];
        }

        cout << '\n';
    }

    return 0;
}
