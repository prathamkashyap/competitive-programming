#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    bool seen[26] = {};
    for (char c : s)
        seen[c - 'a'] = true;

    string ans;
    bool first = true;

    for (int c = 0; c < 26; ++c) {
        if (!seen[c])
            continue;

        string cur;

        for (char x : s) {
            if (x != char('a' + c))
                cur += x;
        }

        if (first || cur < ans) {
            ans = cur;
            first = false;
        }
    }

    cout << ans << '\n';

    return 0;
}