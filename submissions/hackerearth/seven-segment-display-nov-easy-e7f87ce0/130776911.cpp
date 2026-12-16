#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> stick = {6, 2, 5, 5, 4, 5, 6, 3, 7, 6};

    int t;
    cin >> t;

    while (t--) {
        string s;
        cin >> s;

        int matches = 0;

        for (char c : s)
            matches += stick[c - '0'];

        if (matches & 1) {
            cout << '7';
            matches -= 3;
        }

        while (matches > 0) {
            cout << '1';
            matches -= 2;
        }

        cout << '\n';
    }

    return 0;
}