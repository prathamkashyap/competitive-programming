#include <iostream>
#include <vector>
#include <array>
#include <algorithm>

using namespace std;

using ll = long long;

const ll MOD = 1000000009LL;

class Solver {
    int n;
    ll alpha, beta;
    vector<ll> a, catalan;
    vector<vector<array<ll, 2>>> dp;

    ll solve(int l, int r, int parity) {
        if (l > r)
            return 0;

        ll &ans = dp[l][r][parity];

        if (ans != -1)
            return ans;

        ans = 0;

        ll coefficient = (parity == 0)
            ? alpha
            : (MOD - beta) % MOD;

        for (int root = l; root <= r; root++) {
            int leftSize = root - l;
            int rightSize = r - root;

            ll left = solve(l, root - 1, parity ^ 1);
            ll right = solve(root + 1, r, parity ^ 1);

            ll leftContribution =
                left * catalan[rightSize] % MOD;

            ll rightContribution =
                right * catalan[leftSize] % MOD;

            ll totalTrees =
                catalan[leftSize] * catalan[rightSize] % MOD;

            ll rootContribution =
                totalTrees * (a[root] % MOD) % MOD;

            rootContribution =
                rootContribution * coefficient % MOD;

            ans = (ans + leftContribution) % MOD;
            ans = (ans + rightContribution) % MOD;
            ans = (ans + rootContribution) % MOD;
        }

        return ans;
    }

public:
    ll run(vector<ll> values, ll alphaValue, ll betaValue) {
        n = values.size();
        alpha = alphaValue % MOD;
        beta = betaValue % MOD;
        a = move(values);

        sort(a.begin(), a.end());

        catalan.assign(n + 1, 0);
        catalan[0] = 1;

        for (int len = 1; len <= n; len++) {
            for (int leftSize = 0; leftSize < len; leftSize++) {
                int rightSize = len - leftSize - 1;

                catalan[len] =
                    (catalan[len] +
                     catalan[leftSize] * catalan[rightSize] % MOD)
                    % MOD;
            }
        }

        dp.assign(
            n,
            vector<array<ll, 2>>(n, array<ll, 2>{-1, -1})
        );

        return solve(0, n - 1, 0);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        ll alpha, beta;

        cin >> n;
        cin >> alpha >> beta;

        vector<ll> a(n);

        for (int i = 0; i < n; i++)
            cin >> a[i];

        Solver solver;
        cout << solver.run(a, alpha, beta) << '\n';
    }

    return 0;
}
