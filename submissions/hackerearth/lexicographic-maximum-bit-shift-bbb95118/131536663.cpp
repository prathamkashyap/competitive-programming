#include <iostream>
using namespace std;

using ll = long long;

ll solve(ll x) {
    int len = 64 - __builtin_clzll(x);
    int cnt = __builtin_popcountll(x);

    return (1LL << len) - (1LL << (len - cnt));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    while (n--) {
        ll x;
        cin >> x;

        cout << solve(x) << ' ';
    }

    cout << '\n';

    return 0;
}