#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        unsigned long long L, R;
        cin >> L >> R;

        unsigned long long answer = L;
        int minBits = __builtin_popcountll(L);

        for (int bit = 0; bit < 64; bit++) {
            // We can only make x > L by changing a 0 bit of L to 1.
            if (((L >> bit) & 1ULL) == 0) {
                unsigned long long candidate;

                // Keep all bits above 'bit', set this bit,
                // and make all lower bits zero.
                candidate = (L >> (bit + 1)) << (bit + 1);
                candidate |= (1ULL << bit);

                if (candidate >= L && candidate <= R) {
                    int bits = __builtin_popcountll(candidate);

                    if (bits < minBits ||
                        (bits == minBits && candidate < answer)) {
                        minBits = bits;
                        answer = candidate;
                    }
                }
            }
        }

        cout << answer << '\n';
    }

    return 0;
}