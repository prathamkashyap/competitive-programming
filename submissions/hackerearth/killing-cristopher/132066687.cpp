#include <iostream>
#include <vector>

using namespace std;

using ll = long long;

const int MAXP = 1000000;

vector<int> primes;

void sieve() {
    vector<bool> isPrime(MAXP + 1, true);
    isPrime[0] = isPrime[1] = false;

    for (int i = 2; i <= MAXP; ++i) {
        if (!isPrime[i])
            continue;

        primes.push_back(i);

        if ((ll)i * i <= MAXP) {
            for (int j = i * i; j <= MAXP; j += i)
                isPrime[j] = false;
        }
    }
}

bool isSquare(ll n) {
    ll x = 0;

    // sqrt decomposition using binary search
    ll l = 0, r = 1000000;

    while (l <= r) {
        ll mid = (l + r) / 2;

        if (mid * mid == n)
            return true;

        if (mid * mid < n)
            l = mid + 1;
        else
            r = mid - 1;
    }

    return false;
}

bool isTwiceSquare(ll n) {
    if (n % 2 != 0)
        return false;

    return isSquare(n / 2);
}

void solve() {
    ll n;
    cin >> n;

    if (n == 0) {
        cout << 1 << '\n';
        return;
    }

    ll x = n;
    ll ways = 1;
    bool ok = true;

    for (int p : primes) {
        if ((ll)p * p > x)
            break;

        if (x % p != 0)
            continue;

        int e = 0;

        while (x % p == 0) {
            x /= p;
            ++e;
        }

        if (p % 4 == 3) {
            if (e & 1) {
                ok = false;
                break;
            }
        } else if (p % 4 == 1) {
            ways *= (e + 1);
        }
    }

    if (!ok) {
        cout << 0 << '\n';
        return;
    }

    // Remaining prime factor
    if (x > 1) {
        if (x % 4 == 3) {
            // exponent is 1, hence impossible
            cout << 0 << '\n';
            return;
        }

        if (x % 4 == 1)
            ways *= 2;
    }

    // r2(N): ordered + signed representations
    ll r2 = 4 * ways;

    ll axis = isSquare(n) ? 1 : 0;
    ll diagonal = isTwiceSquare(n) ? 1 : 0;

    ll ans = (r2 + 4 * axis + 4 * diagonal) / 8;

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve();

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}