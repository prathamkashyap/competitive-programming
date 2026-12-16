#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<int> a(n), b(n);

        for (int &x : a)
            cin >> x;

        unordered_map<int, int> pos;

        for (int i = 0; i < n; i++) {
            cin >> b[i];
            pos[b[i]] = i;
        }

        int ans = 0;
        int l = 0;

        int mn = n;
        int mx = -1;

        for (int i = 0; i < n; i++) {
            int p = pos[a[i]];

            mn = min(mn, p);
            mx = max(mx, p);

            if (mn == l && mx == i) {
                ans++;
                l = i + 1;

                mn = n;
                mx = -1;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}