#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> cost(n);

    for (int &x : cost)
        cin >> x;

    int ans = 0;
    vector<bool> seen(2000 * n);

    for (int mask = 0; mask < (1 << n); mask++) {
        int sum = 0;

        for (int j = 0; j < n; j++) {
            if (mask & (1 << j))
                sum += cost[j];
        }

        if (sum > 0 && sum % 2 == 0 && !seen[sum]) {
            ans++;
            seen[sum] = true;
        }
    }

    cout << ans << '\n';

    return 0;
}