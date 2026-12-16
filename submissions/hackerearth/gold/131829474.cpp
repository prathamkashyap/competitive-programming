#include <iostream>
#include <cmath>

using namespace std;

using ll = long long;

ll power(ll a, int e, ll n) {
    ll res = 1;

    while (e--) {
        if (res > n / a)
            return n + 1;
        res *= a;
    }

    return res;
}

bool isPrime(ll n) {
    if (n < 2)
        return false;

    if (n % 2 == 0)
        return n == 2;

    for (ll i = 3; i <= n / i; i += 2) {
        if (n % i == 0)
            return false;
    }

    return true;
}

bool isPrimePower(ll n) {
    if (n < 2)
        return false;

    if (isPrime(n))
        return true;

    for (int k = 2; k <= 60; ++k) {
        ll x = pow((long double)n, 1.0L / k);

        for (ll a = max(2LL, x - 2); a <= x + 2; ++a) {
            if (power(a, k, n) == n && isPrime(a))
                return true;
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    cin >> n;

    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    // Product of all numbers coprime to n modulo n.
    //
    // It is -1 modulo n exactly when:
    // n = 2, 4, p^k, or 2*p^k
    // where p is an odd prime.
    //
    // Otherwise it is 1.

    if (n == 2 || n == 4 || isPrimePower(n)) {
        cout << n - 1 << '\n';
    }
    else if (n % 2 == 0 && isPrimePower(n / 2)) {
        cout << n - 1 << '\n';
    }
    else {
        cout << 1 << '\n';
    }

    return 0;
}