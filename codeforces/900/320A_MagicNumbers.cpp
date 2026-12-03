#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;

    int i = 0, n = s.size();

    while (i < n) {
        if (s[i] == '1') {
            i++;

            if (i < n && s[i] == '4') {
                i++;

                if (i < n && s[i] == '4')
                    i++;
            }
        } else {
            cout << "NO\n";
            return 0;
        }
    }

    cout << "YES\n";
    return 0;
}