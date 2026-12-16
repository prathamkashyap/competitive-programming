#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int z = 0, o = 0;

    for (char c : s) {
        if (c == 'z')
            z++;
        else
            o++;
    }

    cout << (o == 2 * z ? "Yes" : "No");

    return 0;
}