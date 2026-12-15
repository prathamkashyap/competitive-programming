#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N, X, Y;
        cin >> N >> X >> Y;

        int D = X ^ Y;
        const int M = 1 << 20;

        vector<long long> cnt(M, 0);

        for (int i = 0; i < N; ++i) {
            int x;
            cin >> x;
            ++cnt[x & D];
        }

        long long ans = 0;

        for (int i = 0; i < N; ++i) {
            int x;
            cin >> x;
            ans += cnt[x & D];
        }

        cout << ans << '\n';
    }

    return 0;
}