#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, q;
        cin >> n >> q;

        string s;
        cin >> s;

        // pref[i] = color changes from house 0 to house i.
        vector<int> pref(n, 0);

        for (int i = 1; i < n; ++i)
            pref[i] = pref[i - 1] + (s[i] != s[i - 1]);

        // Total color changes around the entire circle.
        int total = pref[n - 1] + (s[n - 1] != s[0]);

        while (q--) {
            int x, y;
            cin >> x >> y;

            --x;
            --y;

            if (x > y)
                swap(x, y);

            int cnt = pref[y] - pref[x];

            cout << min(cnt, total - cnt) << '\n';
        }
    }

    return 0;
}