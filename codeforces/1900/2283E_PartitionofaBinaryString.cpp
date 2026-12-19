#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    static constexpr int MOD = 998244353;
    static constexpr int MAXN = 5000;

    // Precompute ways[L]: number of tilings of length L using blocks of size 2 and 3
    vector<int> ways(MAXN + 1, 0);
    ways[0] = 1;
    ways[1] = 0;
    ways[2] = 1;
    ways[3] = 1;
    for (int i = 4; i <= MAXN; ++i) {
        int val = ways[i - 2] + ways[i - 3];
        if (val >= MOD) {
            val -= MOD;
        }
        ways[i] = val;
    }

    // Precompute Bell numbers bell[0..MAXN] using the Bell triangle
    vector<int> bell(MAXN + 1, 0);
    vector<int> prev(MAXN + 1, 0);
    vector<int> curr(MAXN + 1, 0);

    bell[0] = 1;
    prev[0] = 1;
    for (int i = 1; i <= MAXN; ++i) {
        curr[0] = prev[i - 1];
        bell[i] = curr[0];
        for (int j = 1; j <= i; ++j) {
            int val = curr[j - 1] + prev[j - 1];
            if (val >= MOD) {
                val -= MOD;
            }
            curr[j] = val;
        }
        prev.swap(curr);
    }

    int t;
    if (!(cin >> t)) {
        return 0;
    }

    while (t--) {
        int n;
        string s;
        cin >> n >> s;

        int max_cost = n;
        long long ans_ways = 1;
        int cnt0 = 0;
        int cnt1 = 0;

        int i = 0;
        while (i < n) {
            int j = i;
            while (j + 1 < n && s[j + 1] != s[j]) {
                ++j;
            }

            int len = j - i + 1;
            if (len == 1) {
                if (s[i] == '0') {
                    ++cnt0;
                } else {
                    ++cnt1;
                }
            } else {
                max_cost += len;
                ans_ways = (ans_ways * ways[len]) % MOD;
            }

            i = j + 1;
        }

        ans_ways = (ans_ways * bell[cnt0]) % MOD;
        ans_ways = (ans_ways * bell[cnt1]) % MOD;

        cout << max_cost << ' ' << ans_ways << '\n';
    }

    return 0;
}
