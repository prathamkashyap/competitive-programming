#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;

    int mn = 0, mx = 0, cnt = 0;

    for (char c : s) {
        if (c == 'v') {
            cnt++;
            mx++;
        } else if (c == 'w') {
            cnt += 2;
            mx += 2;
        } else {
            mn += (cnt + 1) / 2 + 1;
            mx++;
            cnt = 0;
        }
    }

    mn += (cnt + 1) / 2;

    cout << mn << ' ' << mx << '\n';

    return 0;
}