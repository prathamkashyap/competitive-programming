#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

using ll = long long;
using ull = unsigned long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // All primes <= 100
    vector<int> primes = {
        2, 3, 5, 7, 11, 13, 17, 19, 23,
        29, 31, 37, 41, 43, 47, 53, 59,
        61, 67, 71, 73, 79, 83, 89, 97
    };

    unordered_map<ull, ll> freq;

    // Prefix state 0 occurs once before processing the array.
    freq[0] = 1;

    ull state = 0;

    ll ans = 0;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        for (int p = 0; p < (int)primes.size(); p++) {
            int cnt = 0;

            while (x % primes[p] == 0) {
                x /= primes[p];
                cnt++;
            }

            if (cnt > 0) {
                int shift = 2 * p;

                ull mask = 3ULL << shift;

                // Current exponent modulo 3
                ull oldValue = (state >> shift) & 3ULL;

                // Add exponent and take modulo 3
                ull newValue = (oldValue + cnt) % 3;

                // Replace those two bits
                state &= ~mask;
                state |= newValue << shift;
            }

            if (x == 1)
                break;
        }

        // Every previous occurrence of this state forms
        // a subarray whose product is a perfect cube.
        ans += freq[state];

        freq[state]++;
    }

    cout << ans << '\n';

    return 0;
}