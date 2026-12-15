#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1);
    long long even = 0, odd = 0;

    for (int i = 1; i <= n; i++) {
        cin >> a[i];

        if (a[i] % 2 == 0)
            even++;
        else
            odd++;
    }

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
    }

    while (q--) {
        int u, x;
        cin >> u >> x;

        if (a[u] % 2 == 0)
            even--;
        else
            odd--;

        a[u] = x;

        if (a[u] % 2 == 0)
            even++;
        else
            odd++;

        long long ans = n;
        ans += even * (even - 1) / 2;
        ans += odd * (odd - 1) / 2;

        cout << ans << ' ';
    }

    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
        solve();

    return 0;
}