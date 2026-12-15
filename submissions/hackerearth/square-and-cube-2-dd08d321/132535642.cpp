#include <iostream>
#include <vector>
#include <array>
#include <random>
#include <cstdint>
using namespace std;

using ull = uint64_t;

const int MX = 100000;
const int D = 32;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> spf(MX + 1);

    for (int i = 2; i <= MX; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            if (1LL * i * i <= MX) {
                for (int j = i * i; j <= MX; j += i) {
                    if (spf[j] == 0)
                        spf[j] = i;
                }
            }
        }
    }

    mt19937_64 rng(712367821);
    vector<ull> h2(MX + 1);
    vector<array<unsigned char, D>> h3(MX + 1);

    for (int p = 2; p <= MX; ++p) {
        h2[p] = rng();
        for (int d = 0; d < D; ++d)
            h3[p][d] = rng() % 3;
    }

    int n, q;
    cin >> n >> q;

    vector<ull> pref2(n + 1, 0);
    vector<int> neg(n + 1, 0), zero(n + 1, 0);

    vector<array<unsigned char, D>> pref3(
        n + 1, array<unsigned char, D>{}
    );

    for (int i = 1; i <= n; ++i) {
        int a;
        cin >> a;

        pref2[i] = pref2[i - 1];
        neg[i] = neg[i - 1] ^ (a < 0);
        zero[i] = zero[i - 1] + (a == 0);
        pref3[i] = pref3[i - 1];

        int x = (a < 0 ? -a : a);

        while (x > 1) {
            int p = spf[x], e = 0;

            while (x % p == 0) {
                x /= p;
                ++e;
            }

            if (e & 1)
                pref2[i] ^= h2[p];

            for (int d = 0; d < D; ++d) {
                pref3[i][d] =
                    (pref3[i][d] + (e % 3) * h3[p][d]) % 3;
            }
        }
    }

    while (q--) {
        int l, r;
        cin >> l >> r;

        bool hasZero = zero[r] != zero[l - 1];

        bool square = hasZero ||
            ((neg[r] ^ neg[l - 1]) == 0 &&
             (pref2[r] ^ pref2[l - 1]) == 0);

        bool cube = hasZero;

        if (!hasZero) {
            cube = true;

            for (int d = 0; d < D; ++d) {
                if (pref3[r][d] != pref3[l - 1][d]) {
                    cube = false;
                    break;
                }
            }
        }

        if (square && cube)
            cout << "Both\n";
        else if (square)
            cout << "Square\n";
        else if (cube)
            cout << "Cube\n";
        else
            cout << "None\n";
    }

    return 0;
}