#include <iostream>
#include <string>

using namespace std;

bool vowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' ||
           c == 'o' || c == 'u';
}

void solve() {
    int n;
    string s;
    cin >> n >> s;

    string ans;
    ans += char(s[0] - 'a' + 'A');

    int i = 1;

    while (i < n) {
        if (vowel(s[i])) {
            char c = s[i];
            ans += c;

            while (i < n && s[i] == c)
                ++i;
        } else {
            int j = i;

            while (j < n && !vowel(s[j]))
                ++j;

            ans += to_string(j - i);
            i = j;
        }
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