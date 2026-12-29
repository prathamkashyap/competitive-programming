#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, k;
    if (!(cin >> n >> k)) return 0;

    auto lines_written = [&](long long v) -> long long {
        long long total = 0;
        while (v > 0) {
            total += v;
            if (total >= n) return total;
            v /= k;
        }
        return total;
    };

    long long lo = 1, hi = n;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (lines_written(mid) >= n) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }

    cout << lo << '\n';
    return 0;
}
