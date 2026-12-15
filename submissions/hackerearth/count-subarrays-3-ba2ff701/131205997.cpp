#include <iostream>
using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        long long cnt[2] = {1, 0};
        long long ans = 0;
        int parity = 0;

        for (int i = 0; i < N; i++) {
            long long x;
            cin >> x;

            parity ^= (__builtin_popcountll(x) & 1);

            ans += cnt[parity ^ 1];
            cnt[parity]++;
        }

        cout << ans << '\n';
    }

    return 0;
}