#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdio>

using namespace std;

const int MOD = 1000000007;

// Fast buffered I/O
namespace FastIO {
    const int BUF_SIZE = 1 << 16;
    char in_buf[BUF_SIZE], out_buf[BUF_SIZE];
    int in_pos = 0, in_len = 0, out_pos = 0;

    inline char nextChar() {
        if (in_pos == in_len) {
            in_pos = 0;
            in_len = (int)fread(in_buf, 1, BUF_SIZE, stdin);
            if (in_len == 0) return EOF;
        }
        return in_buf[in_pos++];
    }

    template <typename T>
    inline bool nextInt(T& out) {
        char c = nextChar();
        while (c != EOF && (c < '0' || c > '9')) c = nextChar();
        if (c == EOF) return false;
        out = 0;
        while (c >= '0' && c <= '9') {
            out = out * 10 + (c - '0');
            c = nextChar();
        }
        return true;
    }

    inline void flushOut() {
        if (out_pos > 0) {
            fwrite(out_buf, 1, out_pos, stdout);
            out_pos = 0;
        }
    }

    inline void printIntLn(int x) {
        if (out_pos > BUF_SIZE - 16) flushOut();
        if (x == 0) {
            out_buf[out_pos++] = '0';
            out_buf[out_pos++] = '\n';
            return;
        }
        char tmp[12];
        int len = 0;
        while (x > 0) {
            tmp[len++] = char('0' + (x % 10));
            x /= 10;
        }
        while (len > 0) {
            out_buf[out_pos++] = tmp[--len];
        }
        out_buf[out_pos++] = '\n';
    }
}

int dp_table[18000]; // Max d(m) for m <= 10^14 is 17,280

int main() {
    int n;
    long long m;
    if (!FastIO::nextInt(n) || !FastIO::nextInt(m)) return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        FastIO::nextInt(a[i]);
    }

    // 1. Prime factorize m
    vector<pair<long long, int>> primes;
    long long temp = m;
    for (long long p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            int cnt = 0;
            while (temp % p == 0) {
                temp /= p;
                cnt++;
            }
            primes.push_back({p, cnt});
        }
    }
    if (temp > 1) {
        primes.push_back({temp, 1});
    }

    // 2. Partition prime factors into balanced sets A and B
    sort(primes.begin(), primes.end(), [](const auto& x, const auto& y) {
        return x.second > y.second;
    });

    vector<pair<long long, int>> groupA, groupB;
    long long prodA = 1, prodB = 1;
    for (auto& pr : primes) {
        if (prodA <= prodB) {
            groupA.push_back(pr);
            prodA *= (pr.second + 1);
        } else {
            groupB.push_back(pr);
            prodB *= (pr.second + 1);
        }
    }

    // If single large prime power caused imbalance (e.g., m = 2^46), split its exponent
    if (groupB.empty() && !groupA.empty() && groupA[0].second > 1) {
        int e = groupA[0].second;
        int eA = e / 2;
        int eB = e - eA;
        long long p = groupA[0].first;
        groupA[0].second = eA;
        groupB.push_back({p, eB});
    }

    auto buildDivs = [](const vector<pair<long long, int>>& grp) {
        vector<long long> divs = {1};
        for (auto& pr : grp) {
            int sz = (int)divs.size();
            long long p_pow = 1;
            for (int e = 1; e <= pr.second; e++) {
                p_pow *= pr.first;
                for (int i = 0; i < sz; i++) {
                    divs.push_back(divs[i] * p_pow);
                }
            }
        }
        sort(divs.begin(), divs.end());
        return divs;
    };

    vector<long long> divsA = buildDivs(groupA);
    vector<long long> divsB = buildDivs(groupB);

    int szA = (int)divsA.size();
    int szB = (int)divsB.size();

    // Precompute divisors in A and multiples in B
    vector<vector<int>> subDivsA(szA);
    for (int i = 0; i < szA; i++) {
        for (int j = 0; j <= i; j++) {
            if (divsA[i] % divsA[j] == 0) {
                subDivsA[i].push_back(j);
            }
        }
    }

    vector<vector<int>> supMultsB(szB);
    for (int i = 0; i < szB; i++) {
        for (int j = i; j < szB; j++) {
            if (divsB[j] % divsB[i] == 0) {
                supMultsB[i].push_back(j);
            }
        }
    }

    long long mA = divsA.back();
    long long mB = divsB.back();

    auto gcd_ll = [](long long x, long long y) {
        while (y) {
            x %= y;
            swap(x, y);
        }
        return x;
    };

    for (int i = 0; i < n; i++) {
        long long valA = gcd_ll(a[i], mA);
        // Note: if exponent was split across A and B, valB is a[i] / valA
        long long valB = (mA * mB == m) ? (a[i] / valA) : gcd_ll(a[i], mB);

        int idxA = (int)(lower_bound(divsA.begin(), divsA.end(), valA) - divsA.begin());
        int idxB = (int)(lower_bound(divsB.begin(), divsB.end(), valB) - divsB.begin());

        long long ways = (i == 0) ? 1 : 0;

        for (int uA : subDivsA[idxA]) {
            ways += dp_table[uA * szB + idxB];
        }
        int w_mod = (int)(ways % MOD);

        FastIO::printIntLn(w_mod);

        if (w_mod > 0) {
            int row_offset = idxA * szB;
            for (int wB : supMultsB[idxB]) {
                int pos = row_offset + wB;
                dp_table[pos] += w_mod;
                if (dp_table[pos] >= MOD) dp_table[pos] -= MOD;
            }
        }
    }

    FastIO::flushOut();
    return 0;
}
