#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);
    int totalOnes = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        totalOnes += a[i];
    }

    int left = 0;
    int zeros = 0;
    int ans = 0;

    for (int right = 0; right < n; right++) {
        if (a[right] == 0) {
            zeros++;
        }

        while (zeros > 1) {
            if (a[left] == 0) {
                zeros--;
            }
            left++;
        }

        ans = max(ans, min(right - left + 1, totalOnes));
    }

    cout << ans << '\n';

    return 0;
}