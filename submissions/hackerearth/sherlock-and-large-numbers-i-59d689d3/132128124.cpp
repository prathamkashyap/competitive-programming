#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

const int MAXA = 1000000;
const ll MOD = 1000000007LL;

ll modPow(ll a, ll b) {
    ll res = 1;

    while (b > 0) {
        if (b & 1)
            res = res * a % MOD;

        a = a * a % MOD;
        b >>= 1;
    }

    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> spf(MAXA + 1);

    for (int i = 0; i <= MAXA; ++i)
        spf[i] = i;

    for (int i = 2; 1LL * i * i <= MAXA; ++i) {
        if (spf[i] != i)
            continue;

        for (int j = i * i; j <= MAXA; j += i) {
            if (spf[j] == j)
                spf[j] = i;
        }
    }

    int t;
    cin >> t;

    while (t--) {
        int n, m;
        cin >> n >> m;

        vector<int> cntA(MAXA + 1, 0);
        vector<int> cntB(MAXA + 1, 0);

        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;

            while (x > 1) {
                int p = spf[x];
                int cnt = 0;

                while (x % p == 0) {
                    x /= p;
                    ++cnt;
                }

                cntA[p] += cnt;
            }
        }

        for (int i = 0; i < m; ++i) {
            int x;
            cin >> x;

            while (x > 1) {
                int p = spf[x];
                int cnt = 0;

                while (x % p == 0) {
                    x /= p;
                    ++cnt;
                }

                cntB[p] += cnt;
            }
        }

        ll p = 1;
        ll q = 1;

        for (int i = 2; i <= MAXA; ++i) {
            if (cntA[i] > cntB[i]) {
                p = p * modPow(i, cntA[i] - cntB[i]) % MOD;
            }
            else if (cntB[i] > cntA[i]) {
                q = q * modPow(i, cntB[i] - cntA[i]) % MOD;
            }
        }

        cout << p << ' ' << q << '\n';
    }

    return 0;
}