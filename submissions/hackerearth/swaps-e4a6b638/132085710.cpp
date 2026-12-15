#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> a(n);

    int good = 0;

    for (int &x : a) {
        cin >> x;

        if (x >= k)
            ++good;
    }

    if (good == 0 || good == n) {
        cout << 0 << '\n';
        return 0;
    }

    int bad = 0;

    for (int i = 0; i < good; ++i) {
        if (a[i] < k)
            ++bad;
    }

    int ans = bad;

    for (int i = good; i < n; ++i) {
        if (a[i] < k)
            ++bad;

        if (a[i - good] < k)
            --bad;

        ans = min(ans, bad);
    }

    cout << ans << '\n';

    return 0;
}