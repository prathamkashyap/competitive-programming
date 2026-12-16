#include <iostream>
using namespace std;

long long solve(long long n) {
    long long ans = 0;

    for (long long i = 1; i <= n; ) {
        long long q = n / i;
        long long last = n / q;

        ans += q * (last - i + 1);

        i = last + 1;
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long n;
        cin >> n;

        cout << solve(n) << '\n';
    }

    return 0;
}