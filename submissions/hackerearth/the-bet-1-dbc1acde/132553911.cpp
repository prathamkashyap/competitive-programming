
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long x, y, z, a, b;
        cin >> x >> y >> z;
        cin >> a >> b;

        int best = -1, ans = 0;

        for (int s = 0; s <= x; s++) {
            int cnt = 0;

            for (int mask = 0; mask < 8; mask++) {
                long long p = x + ((mask & 1) ? s : -s);
                long long q = y + ((mask & 2) ? a : -a);
                long long r = z + ((mask & 4) ? b : -b);

                if (p > q && p > r)
                    cnt++;
            }

            if (cnt > best) {
                best = cnt;
                ans = s;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
