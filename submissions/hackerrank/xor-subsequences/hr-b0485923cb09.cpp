#include <iostream>
#include <vector>

using namespace std;

void fwht(vector<long long>& a, bool invert) {
    int n = a.size();
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += (len << 1)) {
            for (int j = 0; j < len; ++j) {
                long long u = a[i + j];
                long long v = a[i + j + len];
                a[i + j] = u + v;
                a[i + j + len] = u - v;
            }
        }
    }
    if (invert) {
        for (int i = 0; i < n; ++i) {
            a[i] /= n;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    constexpr int MAXV = 1 << 16; // 65536
    vector<long long> cnt(MAXV, 0);

    int cur_xor = 0;
    cnt[0] = 1; // empty prefix P_0 = 0

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        cur_xor ^= x;
        cnt[cur_xor]++;
    }

    // Compute XOR convolution of prefix counts with itself
    fwht(cnt, false);
    for (int i = 0; i < MAXV; ++i) {
        cnt[i] *= cnt[i];
    }
    fwht(cnt, true);

    int best_val = 0;
    long long best_freq = -1;

    for (int v = 0; v < MAXV; ++v) {
        long long freq = (v == 0) ? (cnt[0] - (n + 1)) / 2 : cnt[v] / 2;
        if (freq > best_freq) {
            best_freq = freq;
            best_val = v;
        }
    }

    cout << best_val << ' ' << best_freq << '\n';
    return 0;
}
