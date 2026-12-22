#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

static constexpr int MOD = 998244353;

inline int add_mod(int a, int b) {
    a += b;
    if (a >= MOD) a -= MOD;
    return a;
}

inline int sub_mod(int a, int b) {
    a -= b;
    if (a < 0) a += MOD;
    return a;
}

int mod_pow(long long base, int exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return static_cast<int>(res);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    vector<int> n(t), m(t), lim(t), ans(t, 0);
    int max_n = 0, max_x = 0, max_d = 0;
    for (int i = 0; i < t; ++i) {
        cin >> n[i] >> m[i];
        lim[i] = min(n[i], m[i] + 1);
        max_n = max(max_n, n[i]);
        max_x = max(max_x, m[i] + 2);
        max_d = max(max_d, lim[i]);
    }

    // Precompute factorials and inverse factorials for nCr
    vector<long long> fact(max_n + 1, 1), inv_fact(max_n + 1, 1);
    for (int i = 1; i <= max_n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    inv_fact[max_n] = mod_pow(fact[max_n], MOD - 2);
    for (int i = max_n; i >= 1; --i) {
        inv_fact[i - 1] = inv_fact[i] * i % MOD;
    }

    auto C = [&](int N, int K) -> int {
        if (K < 0 || K > N) return 0;
        return static_cast<int>(fact[N] * inv_fact[K] % MOD * inv_fact[N - K] % MOD);
    };

    // dp[x] = number of strictly increasing sequences
    //         2 = v_1 < v_2 < ... < v_d = x with v_{j+1} <= 2 * v_j - 1.
    vector<int> dp(max_x + 1, 0), pref(max_x + 1, 0);
    int L = 2, R = 2;
    dp[2] = 1;

    vector<int> active(t);
    iota(active.begin(), active.end(), 0);

    for (int d = 2; d <= max_d; ++d) {
        // Prefix sums of layer d - 1 over its active range [L, R]
        pref[L - 1] = 0;
        for (int x = L; x <= R; ++x) {
            pref[x] = add_mod(pref[x - 1], dp[x]);
        }

        // Transition to layer d
        int new_L = d + 1;
        int new_R = min(max_x, 2 * R - 1);
        for (int x = new_L; x <= new_R; ++x) {
            int hi = min(x - 1, R);
            int lo = max(x >> 1, L - 1);
            dp[x] = sub_mod(pref[hi], pref[lo]);
        }
        L = new_L;
        R = new_R;

        // Add contributions for all queries that still have lim[i] >= d
        for (size_t idx = 0; idx < active.size(); ) {
            int i = active[idx];
            if (lim[i] < d) {
                active[idx] = active.back();
                active.pop_back();
                continue;
            }
            int x = m[i] + 2;
            if (L <= x && x <= R) {
                int ways = static_cast<int>(1LL * dp[x] * C(n[i], d) % MOD);
                ans[i] = add_mod(ans[i], ways);
            }
            ++idx;
        }
    }

    for (int i = 0; i < t; ++i) {
        cout << ans[i] << '\n';
    }

    return 0;
}
