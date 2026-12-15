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

        vector<int> a(n);

        for (int &x : a)
            cin >> x;

        int ans = a[0] + a[1];

        for (int i = 1; i < n - 1; ++i)
            ans = min(ans, a[i] + a[i + 1]);

        cout << ans << '\n';
    }

    return 0;
}