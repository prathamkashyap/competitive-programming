#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
using ll = long long;

ll modPow(ll a, ll b) {
    ll res = 1;

    while (b) {
        if (b & 1)
            res = res * a % MOD;

        a = a * a % MOD;
        b >>= 1;
    }

    return res;
}

struct Query {
    int n, k, id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    vector<Query> queries(q);
    int maxN = 0, maxK = 0;

    for (int i = 0; i < q; i++) {
        int n, k;
        cin >> n >> k;

        k = min(k, n * (n - 1) / 2);
        queries[i] = {n, k, i};

        maxN = max(maxN, n);
        maxK = max(maxK, k);
    }

    vector<ll> fact(maxN + 1, 1);
    vector<ll> invFact(maxN + 1, 1);

    for (int i = 1; i <= maxN; i++)
        fact[i] = fact[i - 1] * i % MOD;

    invFact[maxN] = modPow(fact[maxN], MOD - 2);

    for (int i = maxN; i > 0; i--)
        invFact[i - 1] = invFact[i] * i % MOD;

    sort(queries.begin(), queries.end(), [](const Query& a, const Query& b) {
        return a.n < b.n;
    });

    vector<int> dp(maxK + 1, 0);
    vector<int> nextDP(maxK + 1, 0);
    vector<int> sumA(maxK + 1, 0);
    vector<int> sumB(maxK + 1, 0);
    vector<int> ans(q);

    dp[0] = 1;

    int ptr = 0;

    for (int n = 1; n <= maxN; n++) {
        int limit = min(maxK, n * (n - 1) / 2);
        int prevLimit = min(maxK, (n - 1) * (n - 2) / 2);

        int window = 0;

        for (int k = 0; k <= limit; k++) {
            if (k <= prevLimit) {
                window += dp[k];
                if (window >= MOD)
                    window -= MOD;
            }

            if (k >= n && k - n <= prevLimit) {
                window -= dp[k - n];
                if (window < 0)
                    window += MOD;
            }

            nextDP[k] = window;
        }

        dp.swap(nextDP);

        ll cumulative = 0;

        for (int k = 0; k <= maxK; k++) {
            if (k <= limit) {
                cumulative += dp[k];
                if (cumulative >= MOD)
                    cumulative -= MOD;
            }

            ll ways = cumulative * invFact[n] % MOD;

            sumA[k] = (sumA[k] + ways) % MOD;
            sumB[k] = (sumB[k] + ways * n) % MOD;
        }

        while (ptr < q && queries[ptr].n == n) {
            int k = queries[ptr].k;

            ll result = ((n + 1LL) * sumA[k] - sumB[k]) % MOD;

            if (result < 0)
                result += MOD;

            ans[queries[ptr].id] = result * fact[n] % MOD;
            ptr++;
        }
    }

    for (int x : ans)
        cout << x << '\n';

    return 0;
}