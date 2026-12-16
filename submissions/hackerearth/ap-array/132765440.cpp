
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int ans = 2;
    int len = 2;
    int diff = a[1] - a[0];

    for (int i = 2; i < n; i++) {
        int currDiff = a[i] - a[i - 1];

        if (currDiff == diff) {
            len++;
        } else {
            diff = currDiff;
            len = 2;
        }

        ans = max(ans, len);
    }

    cout << ans << '\n';

    return 0;
}
