#include <iostream>
#include <string>

using namespace std;

using ll = long long;

bool isVowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' ||
           c == 'o' || c == 'u' || c == 'A' ||
           c == 'E' || c == 'I' || c == 'O' ||
           c == 'U';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string s;
        cin >> s;

        ll n = s.size(), ans = 0;

        for (ll i = 0; i < n; ++i) {
            if (isVowel(s[i]))
                ans += (i + 1) * (n - i);
        }

        cout << ans << '\n';
    }

    return 0;
}