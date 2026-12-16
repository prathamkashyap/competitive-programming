#include <iostream>

using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    ll sum = 0;

    for (int i = 0; i < n; ++i) {
        ll x;
        cin >> x;

        if (x > 0)
            sum += x;
    }

    if (sum > 0 && (sum & (sum - 1)) == 0)
        cout << "Yes\n";
    else
        cout << "No\n";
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