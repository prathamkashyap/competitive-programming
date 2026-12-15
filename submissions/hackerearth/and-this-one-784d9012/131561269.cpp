#include <iostream>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll n;
        cin >> n;

        int cnt = __builtin_popcountll(n);

        cout << (1LL << cnt) << '\n';
    }

    return 0;
}