#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string n;
        cin >> n;

        int cnt[10] = {};

        for (char c : n)
            ++cnt[c - '0'];

        int mx = 0, ans = 0;

        for (int d = 0; d <= 9; ++d) {
            if (cnt[d] > mx) {
                mx = cnt[d];
                ans = d;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}