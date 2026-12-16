#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long X;
        cin >> X;

        long long ans = 0;
        __int128 p = 1;

        while (p <= X) {
            __int128 low = p;
            __int128 high = min<__int128>(2 * p - 1, X);

            __int128 first = X / (2 * p) + 1;
            first = max(first, low);

            if (first <= high)
                ans += (long long)(high - first + 1);

            p *= 2;
        }

        cout << ans << '\n';
    }

    return 0;
}