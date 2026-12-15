#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000007LL;
static char buf[1 << 25];
size_t bl = 0, bp = 0;

inline int gc() {
    if (bp == bl) {
        bl = fread(buf, 1, sizeof(buf), stdin);
        bp = 0;
        if (bl == 0) return -1;
    }
    return buf[bp++];
}

inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

int main() {
    int n = readInt(), m = readInt();
    static int cnt[20][20];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            int v = readInt();
            if (v >= 0 && v < n) cnt[i][v]++;
        }

    vector<int> dp(1 << n, 0);
    dp[0] = 1;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (!dp[mask]) continue;
        int row = __builtin_popcount(mask);
        if (row >= n) continue;
        for (int v = 0; v < n; v++) {
            if (mask & (1 << v)) continue;
            if (!cnt[row][v]) continue;
            int nm = mask | (1 << v);
            dp[nm] = (dp[nm] + (long long)dp[mask] * cnt[row][v]) % MOD;
        }
    }
    cout << dp[(1 << n) - 1] % MOD << "\n";
    return 0;
}