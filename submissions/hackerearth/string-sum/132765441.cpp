
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int sum = 0;

    for (char c : s) {
        sum += c - 'a' + 1;
    }

    cout << sum << '\n';

    return 0;
}
