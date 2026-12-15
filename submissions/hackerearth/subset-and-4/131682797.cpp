#include <iostream>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        ll z;
        int n;
        cin >> z >> n;

        ll x;
        cin >> x;

        ll ans = x;

        for (int i = 1; i < n; ++i) {
            cin >> x;
            ans &= x;
        }

        cout << ((ans & z) == 0 ? "Yes" : "No") << '\n';
    }

    return 0;
}