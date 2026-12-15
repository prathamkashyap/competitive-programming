#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int parts = 0;
    int value = 0;
    int digits = 0;
    bool valid = true;

    for (int i = 0; i <= (int)s.size(); i++) {
        if (i == (int)s.size() || s[i] == '.') {
            if (digits == 0 || value > 255) {
                valid = false;
                break;
            }

            parts++;
            value = 0;
            digits = 0;
        } else if (s[i] >= '0' && s[i] <= '9') {
            value = value * 10 + (s[i] - '0');
            digits++;

            if (value > 255) {
                valid = false;
                break;
            }
        } else {
            valid = false;
            break;
        }
    }

    cout << (valid && parts == 4 ? "YES" : "NO") << '\n';

    return 0;
}