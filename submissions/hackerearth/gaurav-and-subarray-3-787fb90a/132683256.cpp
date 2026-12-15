#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n);
    vector<int> prefix(n + 1, 0);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        prefix[i + 1] = prefix[i] + __builtin_popcount(a[i]);
    }

    while (q--) {
        int k;
        cin >> k;

        if (k == 0) {
            cout << 1 << '\n';
            continue;
        }

        int ans = n + 1;
        int left = 0;

        for (int right = 0; right < n; right++) {
            while (left <= right &&
                   prefix[right + 1] - prefix[left] >= k) {
                ans = min(ans, right - left + 1);
                left++;
            }
        }

        cout << (ans == n + 1 ? -1 : ans) << '\n';
    }

    return 0;
}