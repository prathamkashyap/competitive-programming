#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    string vow = "AEIOUY";

    if (vow.find(s[2]) != string::npos) {
        cout << "invalid";
        return 0;
    }

    if ((s[0] + s[1]) % 2 ||
        (s[3] + s[4]) % 2 ||
        (s[4] + s[5]) % 2 ||
        (s[7] + s[8]) % 2) {
        cout << "invalid";
    } else {
        cout << "valid";
    }

    return 0;
}