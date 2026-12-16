#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        int ans = 32;

        for (int i = 0; i < n; ++i) {
            unsigned int x;
            cin >> x;

            ans = min(ans, __builtin_popcount(x));
        }

        cout << ans << '\n';
    }

    return 0;
}