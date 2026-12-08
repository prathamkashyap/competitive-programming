#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i];
    }

    for (int j = 1; j + 1 < n; ++j) {
        if (p[j - 1] < p[j] && p[j] > p[j + 1]) {
            cout << "YES\n";
            cout << j << ' ' << (j + 1) << ' ' << (j + 2) << '\n';
            return;
        }
    }

    cout << "NO\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}