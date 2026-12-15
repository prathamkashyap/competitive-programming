#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

string accessoryCollection(long long L, long long A, long long N, long long D) {
    if (D > A || D > N) {
        return "SAD";
    }
    if (D == 1) {
        return to_string(L * A);
    }

    long long rem_L = L - (N - 1);
    long long avail_types = A - (D - 1);

    long long min_x = max(1LL, (rem_L + avail_types - 1) / avail_types);
    long long max_x = (N - 1) / (D - 1);

    if (min_x > max_x) {
        return "SAD";
    }

    long long best_sum = -1;
    long long start_price = A - D + 1;

    for (long long x = min_x; x <= max_x; ++x) {
        // Top D - 1 types: type A gets (N - 1) - (D - 2) * x, and D - 2 types get x each
        long long c_A = (N - 1) - (D - 2) * x;
        long long top_sum = c_A * A + x * ((D - 2) * (2 * A - D + 1) / 2);

        // Remaining L - (N - 1) items placed from price (A - D + 1) downward, at most x each
        long long full_blocks = rem_L / x;
        long long rem = rem_L % x;
        long long rest_sum = x * (full_blocks * (2 * start_price - full_blocks + 1) / 2)
                           + rem * (start_price - full_blocks);

        best_sum = max(best_sum, top_sum + rest_sum);
    }

    return (best_sum == -1) ? "SAD" : to_string(best_sum);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            long long L, A, N, D;
            cin >> L >> A >> N >> D;
            cout << accessoryCollection(L, A, N, D) << '\n';
        }
    }

    return 0;
}
