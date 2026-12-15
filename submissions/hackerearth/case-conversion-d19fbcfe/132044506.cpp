#include <iostream>
#include <string>
#include <cctype>

using namespace std;

void solve() {
    string s;
    cin >> s;

    for (int i = 0; i < (int)s.size(); ++i) {
        if (isupper(s[i])) {
            if (i != 0)
                cout << '_';

            cout << (char)tolower(s[i]);
        } else {
            cout << s[i];
        }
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