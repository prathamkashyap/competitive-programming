#include <iostream>
#include <algorithm>

using namespace std;

using ull = unsigned long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        ull L, R;
        int k;
        cin >> L >> R >> k;

        ull ans = (ull)-1;

        if (__builtin_popcountll(L) == k)
            ans = L;

        for (int b = 0; b <= 60; ++b) {
            if ((L >> b) & 1ULL)
                continue;

            ull high = L >> (b + 1);
            int used = __builtin_popcountll(high);
            int need = k - used - 1;

            if (need < 0 || need > b)
                continue;

            ull low = need == 0 ? 0 : (1ULL << need) - 1;
            ull cur = (high << (b + 1)) | (1ULL << b) | low;

            if (cur >= L && cur <= R)
                ans = min(ans, cur);
        }

        if (ans == (ull)-1)
            cout << -1 << '\n';
        else
            cout << ans << '\n';
    }

    return 0;
}