#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll minimumTime(ll n) {
    ll low = 0, high = n;

    while (low < high) {
        ll mid = low + (high - low + 1) / 2;
        ll stairs = mid * (mid + 1) / 2;

        if (stairs <= n - mid) {
            low = mid;
        } else {
            high = mid - 1;
        }
    }

    ll elevatorTime = 2 * (n - low);
    ll stairsTime = n * (n + 1) / 2;

    return min(elevatorTime, stairsTime);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll n;
        cin >> n;

        cout << minimumTime(n) << '\n';
    }

    return 0;
}
