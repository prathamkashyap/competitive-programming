#include <iostream>
#include <algorithm>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int best[10] = {};
    int ans = 0;

    for (int i = 0; i < n; ++i) {
        ll x;
        cin >> x;

        int mask = 0;

        while (x > 0) {
            mask |= (1 << (x % 10));
            x /= 10;
        }

        int cur = 1;

        for (int d = 0; d < 10; ++d) {
            if (mask & (1 << d))
                cur = max(cur, best[d] + 1);
        }

        for (int d = 0; d < 10; ++d) {
            if (mask & (1 << d))
                best[d] = max(best[d], cur);
        }

        ans = max(ans, cur);
    }

    cout << ans << '\n';

    return 0;
}