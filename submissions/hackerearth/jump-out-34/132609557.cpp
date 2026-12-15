#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n + 1);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    int ans = n + 1;

    for (int i = 1; i <= n; i++) {
        if (i + a[i] > n) {
            ans = i;
            break;
        }
    }

    cout << ans << '\n';

    return 0;
}