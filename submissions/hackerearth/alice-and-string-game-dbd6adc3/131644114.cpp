#include <iostream>
#include <string>

using namespace std;

void solve() {
    string s;
    cin >> s;

    bool vis[26] = {};
    int cnt = 0;

    for (char c : s) {
        if (!vis[c - 'a']) {
            vis[c - 'a'] = true;
            cnt++;
        }
    }

    cout << (cnt % 2 ? "Player1" : "Player2") << '\n';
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