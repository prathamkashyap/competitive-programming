#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

static constexpr long long MOD = 1000000007LL;
static constexpr int MAXN = 200000;

long long fact[MAXN + 1];
long long inv_fact[MAXN + 1];

long long modPow(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1LL) {
            res = (res * base) % MOD;
        }
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return res;
}

void precomputeCombinatorics() {
    fact[0] = 1;
    for (int i = 1; i <= MAXN; ++i) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    inv_fact[MAXN] = modPow(fact[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; --i) {
        inv_fact[i - 1] = (inv_fact[i] * i) % MOD;
    }
}

long long nCr(int n, int r) {
    if (r < 0 || r > n) {
        return 0;
    }
    return (((fact[n] * inv_fact[r]) % MOD) * inv_fact[n - r]) % MOD;
}

void solve() {
    int n, m, q;
    cin >> n >> m >> q;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
    }

    // D[k] = sum_{j=1..k} (a[j] - a[n + 1 - j]) for k = 1..n-1
    vector<pair<long long, int>> entries;
    entries.reserve(n - 1);
    vector<int> pref_zero(n, 0);

    long long diff_sum = 0;
    for (int k = 1; k < n; ++k) {
        diff_sum += a[k] - a[n + 1 - k];
        entries.emplace_back(diff_sum, k);
        pref_zero[k] = pref_zero[k - 1] + (diff_sum == 0 ? 1 : 0);
    }

    sort(entries.begin(), entries.end());

    int need = m - 1;
    int total_zeros = pref_zero[n - 1];

    while (q--) {
        int i;
        long long v;
        cin >> i >> v;

        // Middle element of an odd-length array does not affect D[k]
        if (2 * i == n + 1) {
            cout << nCr(total_zeros, need) << '\n';
            continue;
        }

        // Normalize to i <= n / 2
        if (i > n + 1 - i) {
            i = n + 1 - i;
            v = -v;
        }

        // Outside [i, n - i]: D[k] is unchanged; by symmetry equals 2 * pref_zero[i - 1]
        int outside_zeros = 2 * pref_zero[i - 1];

        // Inside [i, n - i]: D'[k] = 0 iff D[k] = -v
        long long target = -v;
        auto it_l = lower_bound(entries.begin(), entries.end(), make_pair(target, i));
        auto it_r = upper_bound(entries.begin(), entries.end(), make_pair(target, n - i));
        int inside_zeros = static_cast<int>(it_r - it_l);

        cout << nCr(outside_zeros + inside_zeros, need) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    precomputeCombinatorics();

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }

    return 0;
}
