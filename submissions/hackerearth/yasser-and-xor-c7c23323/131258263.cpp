#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> pref(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        pref[i] = pref[i - 1] ^ x;
    }

    while (q--) {
        int l, r;
        cin >> l >> r;

        int ans = pref[l - 1] ^ pref[n] ^ pref[r];
        cout << ans << '\n';
    }

    return 0;
}