#include <bits/stdc++.h>

using namespace std;

/*
 * Complete the 'xorAndSum' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING a
 *  2. STRING b
 */

int xorAndSum(string a, string b) {
    const long long MOD = 1000000007;
    const int K = 314159;
    const int SHIFTS = K + 1;

    reverse(a.begin(), a.end());
    reverse(b.begin(), b.end());

    int n = a.size();
    int m = b.size();

    vector<int> pref(m + 1, 0);

    for (int i = 0; i < m; i++)
        pref[i + 1] = pref[i] + (b[i] - '0');

    long long ans = 0;
    long long power = 1;

    int maxBit = max(n, m + K);

    for (int p = 0; p < maxBit; p++) {
        int l = max(0, p - K);
        int r = min(p, m - 1);

        int ones = 0;

        if (l <= r)
            ones = pref[r + 1] - pref[l];

        int abit = (p < n ? a[p] - '0' : 0);

        long long cnt;

        if (abit == 0)
            cnt = ones;
        else
            cnt = SHIFTS - ones;

        ans = (ans + cnt * power) % MOD;

        power = (power * 2) % MOD;
    }

    return ans;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string a;
    getline(cin, a);

    string b;
    getline(cin, b);

    int result = xorAndSum(a, b);

    fout << result << "\n";

    fout.close();

    return 0;
}
