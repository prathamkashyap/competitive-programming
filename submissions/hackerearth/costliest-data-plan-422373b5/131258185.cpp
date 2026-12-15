#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<long long> a(n);
        vector<int> cnt(31, 0);

        for (int i = 0; i < n; ++i) {
            cin >> a[i];

            for (int bit = 0; bit < 31; ++bit) {
                if (a[i] & (1LL << bit)) {
                    ++cnt[bit];
                }
            }
        }

        // Bits that are present in exactly one data plan.
        long long uniqueBits = 0;

        for (int bit = 0; bit < 31; ++bit) {
            if (cnt[bit] == 1) {
                uniqueBits |= (1LL << bit);
            }
        }

        long long answer = 0;

        for (long long x : a) {
            // x is removable if it contains no uniquely
            // covered friend.
            if ((x & uniqueBits) == 0) {
                answer = max(answer, x);
            }
        }

        cout << answer << '\n';
    }

    return 0;
}