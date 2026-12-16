#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

constexpr long long MOD = 1000000007LL;

long long modPow(long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<long long> queries(q);
    for (int i = 0; i < q; ++i) {
        cin >> queries[i];
    }

    vector<long long> sorted_a = a;
    sort(sorted_a.begin(), sorted_a.end());

    vector<long long> fact(n + 1, 1), invFact(n + 1, 1), pow2(n + 1, 1);
    for (int i = 1; i <= n; ++i) {
        fact[i] = (fact[i - 1] * i) % MOD;
        pow2[i] = (pow2[i - 1] * 2) % MOD;
    }
    invFact[n] = modPow(fact[n], MOD - 2);
    for (int i = n - 1; i >= 0; --i) {
        invFact[i] = (invFact[i + 1] * (i + 1)) % MOD;
    }

    auto nCr = [&](int N, int R) -> long long {
        if (R < 0 || R > N) return 0;
        return (((fact[N] * invFact[R]) % MOD) * invFact[N - R]) % MOD;
    };

    vector<long long> ans_by_L(n, 0);
    int half = (n - 1) / 2;

    long long prefComb = 0;
    for (int L = 0; L <= half; ++L) {
        prefComb = (prefComb + nCr(n - 1, L)) % MOD;
        ans_by_L[L] = prefComb;
    }

    for (int L = half + 1; L < n; ++L) {
        int G = (n - 1) - L;
        long long val = (pow2[n - 1] + nCr(n - 1, L) - ans_by_L[G]) % MOD;
        if (val < 0) val += MOD;
        ans_by_L[L] = val;
    }

    unordered_map<long long, int> rank_of;
    rank_of.reserve(n * 2);
    for (int i = 0; i < n; ++i) {
        rank_of[sorted_a[i]] = i;
    }

    for (int i = 0; i < q; ++i) {
        int L = rank_of[queries[i]];
        cout << ans_by_L[L] << '\n';
    }

    return 0;
}