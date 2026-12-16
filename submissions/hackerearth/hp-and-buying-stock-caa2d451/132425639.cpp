#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    ll cur = 0, ans = 0;

    for (int i = 0; i < n; ++i) {
        ll x;
        cin >> x;

        cur = max(0LL, cur + x);
        ans = max(ans, cur);
    }

    cout << ans << '\n';

    return 0;
}