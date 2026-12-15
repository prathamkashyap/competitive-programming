#include <iostream>
#include <string>

using namespace std;

void solve() {
    string a, b;
    cin >> a >> b;

    bool ok[26] = {};

    for (char c : a)
        ok[c - 'a'] = true;

    for (char c : b) {
        if (ok[c - 'a']) {
            cout << "Yes\n";
            return;
        }
    }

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