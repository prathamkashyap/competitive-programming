#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve() {
    int n;
    string s;
    cin >> n >> s;

    int bal = 0;
    bool has_pos = false, has_neg = false;
    vector<int> color(n);

    for (int i = 0; i < n; ++i) {
        int prev = bal;
        bal += (s[i] == '(' ? 1 : -1);

        if (prev > 0 || bal > 0) {
            color[i] = 1;
            has_pos = true;
        } else {
            color[i] = 2;
            has_neg = true;
        }
    }

    if (bal != 0) {
        cout << -1 << '\n';
        return;
    }

    if (!has_pos || !has_neg) {
        cout << 1 << '\n';
        for (int i = 0; i < n; ++i) {
            cout << 1 << (i + 1 == n ? '\n' : ' ');
        }
    } else {
        cout << 2 << '\n';
        for (int i = 0; i < n; ++i) {
            cout << color[i] << (i + 1 == n ? '\n' : ' ');
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }

    return 0;
}
