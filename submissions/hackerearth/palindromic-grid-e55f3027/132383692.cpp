#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<int> cnt(26, 0);

    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;

        for (char c : s)
            ++cnt[c - 'a'];
    }

    int odd = 0, groups = 0;

    for (int x : cnt) {
        odd += x % 2;
        groups += x / 4;
    }

    int need4 = (n / 2) * (m / 2);
    int need1 = (n % 2 && m % 2) ? 1 : 0;

    if (odd == need1 && groups >= need4)
        cout << "YES\n";
    else
        cout << "NO\n";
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