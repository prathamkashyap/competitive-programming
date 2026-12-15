#include <algorithm>
#include <iostream>

using namespace std;

// Counts total '1' bits across all integers from 0 to x (for x >= 0).
long long onesFromZero(long long x) {
    if (x <= 0) return 0;

    long long k = 0;
    while ((1LL << (k + 1)) <= x) {
        ++k;
    }

    long long pow2k = 1LL << k;
    // 1) Numbers [0, 2^k - 1] have k * 2^(k - 1) set bits total.
    long long bitsBelow = (k == 0) ? 0 : k * (1LL << (k - 1));
    // 2) Numbers [2^k, x] all have bit k set to 1.
    long long msbBits = x - pow2k + 1;
    // 3) Remaining lower bits in [2^k, x] repeat the pattern of [0, x - 2^k].
    long long remBits = onesFromZero(x - pow2k);

    return bitsBelow + msbBits + remBits;
}

// Counts total '1' bits in 32-bit two's complement for integers in [l, r] where l <= r < 0.
long long onesInNegativeRange(long long l, long long r) {
    if (l > r) return 0;
    long long count = r - l + 1;
    // For any negative integer v, its 32-bit two's complement has
    // 32 - popcount(-v - 1) ones, where -v - 1 >= 0.
    long long high = -l - 1;
    long long low = -r - 2;
    long long subtracted = onesFromZero(high) - (low >= 0 ? onesFromZero(low) : 0);
    return 32LL * count - subtracted;
}

long long twosComplement(long long a, long long b) {
    long long total = 0;

    if (a < 0) {
        long long negEnd = min(b, -1LL);
        total += onesInNegativeRange(a, negEnd);
    }

    if (b >= 0) {
        long long posStart = max(a, 0LL);
        total += onesFromZero(b) - (posStart > 0 ? onesFromZero(posStart - 1) : 0);
    }

    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long a, b;
        cin >> a >> b;
        cout << twosComplement(a, b) << '\n';
    }
    return 0;
}
