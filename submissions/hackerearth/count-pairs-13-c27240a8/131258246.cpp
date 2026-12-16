#include <iostream>
using namespace std;

long long pairs(long long n) {
    return n * (n - 1) / 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        long long freq[31] = {};

        for (int i = 0; i < N; i++) {
            int x;
            cin >> x;

            if (x == 0) {
                freq[0]++;
            } else {
                int msb = 31 - __builtin_clz(x);
                freq[msb + 1]++;
            }
        }

        long long ans = pairs(N);

        // Remove invalid pairs having the same positive MSB.
        for (int i = 1; i <= 30; i++) {
            ans -= pairs(freq[i]);
        }

        cout << ans << '\n';
    }

    return 0;
}