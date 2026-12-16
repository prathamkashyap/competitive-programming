#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int m, n;
    cin >> m >> n;

    vector<int> a(n);
    for (int &x : a)
        cin >> x;

    sort(a.begin(), a.end());

    int sum = 0, ans = 0;

    for (int x : a) {
        if (sum + x > m)
            break;

        sum += x;
        ans++;
    }

    cout << ans << '\n';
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