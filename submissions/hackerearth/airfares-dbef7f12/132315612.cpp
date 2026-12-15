#include <iostream>
#include <algorithm>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll P, S, T, H, x;
    cin >> P >> S >> T >> H >> x;

    ll cnt = min(x, S - T);
    ll ans = cnt * P + (x - cnt) * H;

    cout << ans << '\n';

    return 0;
}