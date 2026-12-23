#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        int n;
        cin >> n;

        vector<int> b(n);
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            b[i] = (i & 1) ? -x : x;
        }

        sort(b.begin(), b.end());

        int oddCount = n / 2;
        long long ans = 0;
        for (int i = 0; i < n; ++i) {
            if (i < oddCount) ans -= b[i];
            else ans += b[i];
        }

        cout << ans << '\n';
    }

    return 0;
}
