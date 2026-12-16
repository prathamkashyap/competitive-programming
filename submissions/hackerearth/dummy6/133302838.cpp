#include <iostream>

using namespace std;

void solve(int case_num) {
    long long n;
    cin >> n;

    long long ans = -1;
    // Check b = 1, 2, 3 (period of 5*b mod 3 is 3), requiring:
    // 1) namit = 5 * b >= 5
    // 2) ajay = n - 5 * b is a multiple of 3
    // 3) ajay > namit (Ajay gets strictly more than Namit)
    for (long long b = 1; b <= 3; ++b) {
        long long namit = 5 * b;
        long long ajay = n - namit;
        if (ajay > namit && ajay % 3 == 0) {
            ans = ajay;
            break;
        }
    }

    cout << "Case " << case_num << ": " << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        for (int tc = 1; tc <= t; ++tc) {
            solve(tc);
        }
    }

    return 0;
}
