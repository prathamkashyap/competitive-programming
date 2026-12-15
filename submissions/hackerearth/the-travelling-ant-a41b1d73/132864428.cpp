#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll MOD = 1000000007LL;

using Array = array<ll, 5>;

Array multiply(const Array& a, const Array& b) {
    Array result = {};

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            result[(i + j) % 5] =
                (result[(i + j) % 5] + a[i] * b[j]) % MOD;
        }
    }

    return result;
}

ll solve(ll n) {
    Array result = {1, 0, 0, 0, 0};
    Array base = {0, 1, 0, 0, 1};

    while (n > 0) {
        if (n & 1LL) {
            result = multiply(result, base);
        }

        base = multiply(base, base);
        n >>= 1;
    }

    return result[0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll n;
        cin >> n;

        cout << solve(n) << '\n';
    }

    return 0;
}