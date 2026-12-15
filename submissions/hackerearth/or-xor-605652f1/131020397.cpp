#include <iostream>
using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        ll x;
        cin >> x;

        ll bor = x;
        ll band = x;

        for (int i = 1; i < n; i++) {
            cin >> x;

            bor |= x;
            band &= x;
        }

        ll mixed = bor & ~band;
        int k = __builtin_popcountll(mixed);

        cout << (1LL << k) << '\n';
    }

    return 0;
}