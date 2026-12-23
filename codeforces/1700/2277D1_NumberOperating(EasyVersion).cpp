#include <cstdint>
#include <iostream>

using namespace std;

static constexpr uint64_t MOD = 998244353;
static constexpr int MAXB = 59;

uint64_t V[MAXB + 1];
uint64_t W[MAXB + 1];
uint64_t prefV[MAXB + 1];

static inline uint64_t solve_f(uint64_t n, int top) {
    if (n <= 1) return n;

    uint64_t need = n - 1;
    uint64_t aboveW = 0;
    uint64_t bestG = UINT64_MAX;

    for (int j = top; j >= 0; --j) {
        if (prefV[j] < need) {
            aboveW += W[j];
            if (need <= V[j]) break;
            need -= V[j];
        } else {
            uint64_t cand = aboveW + W[j];
            if (cand < bestG) bestG = cand;
        }
    }

    if (aboveW < bestG) bestG = aboveW;
    return bestG - n;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    prefV[0] = 0;
    for (int j = 0; j <= MAXB; ++j) {
        uint64_t p = 1ULL << (j + 2);
        V[j] = p - 2;
        W[j] = p + static_cast<uint64_t>(j + 1);
        if (j > 0) prefV[j] = prefV[j - 1] + V[j - 1];
    }

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        uint64_t l, r;
        cin >> l >> r;

        int top = 1;
        while (top < MAXB && r > 1 && prefV[top] < r - 1) {
            ++top;
        }

        uint64_t ans = 0;
        for (uint64_t n = l; n <= r; ++n) {
            ans += solve_f(n, top) % MOD;
            if (ans >= MOD) ans -= MOD;
        }

        cout << ans << '\n';
    }

    return 0;
}
