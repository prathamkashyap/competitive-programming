#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll S, X;
    int N;
    cin >> S >> X >> N;

    vector<pair<ll, ll>> a(N);
    ll mx = 0;

    for (auto& [t, y] : a) {
        cin >> t >> y;
        mx = max(mx, t);
    }

    auto can = [&](ll d) {
        ll dist = d * X;

        for (auto [t, y] : a) {
            if (t <= d)
                dist += y - X;
        }

        return dist >= S;
    };

    ll l = 1;
    ll r = mx + (S + X - 1) / X;

    while (l < r) {
        ll mid = l + (r - l) / 2;

        if (can(mid))
            r = mid;
        else
            l = mid + 1;
    }

    cout << l << '\n';

    return 0;
}