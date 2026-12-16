#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    vector<bool> seen(26, false);
    int removals = 0;

    for (char c : s) {
        int index = c - 'a';

        if (seen[index]) {
            removals++;
        } else {
            seen[index] = true;
        }
    }

    cout << removals << '\n';

    return 0;
}