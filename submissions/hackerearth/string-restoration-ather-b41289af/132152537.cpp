#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve() {
    int n;
    cin >> n;

    vector<int> p(n);

    for (int &x : p)
        cin >> x;

    if (p[0] != 1) {
        cout << -1 << '\n';
        return;
    }

    for (int i = 0; i < n; ++i) {
        if (p[i] < 1 || p[i] > 26) {
            cout << -1 << '\n';
            return;
        }

        if (i > 0 && p[i] != p[i - 1] && p[i] != p[i - 1] + 1) {
            cout << -1 << '\n';
            return;
        }
    }

    string s(n, 'a');

    for (int i = 1; i < n; ++i) {
        if (p[i] == p[i - 1])
            s[i] = 'a';
        else
            s[i] = char('a' + p[i - 1]);
    }

    cout << s << '\n';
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