#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int q;
    cin >> q;

    for (int i = 0; i < q; ++i) {
        int idx;
        char ch;
        cin >> idx >> ch;
        s[idx - 1] = ch;
    }

    string str = s;
    string fin = str;

    int m;
    cin >> m;

    while (m--) {
        int a, b;
        cin >> a >> b;
        reverse(fin.begin() + a - 1, fin.begin() + b);
    }

    int ans = 0;

    for (int i = 0; i < (int)str.size(); ++i) {
        if (str[i] == fin[i])
            ++ans;
    }

    cout << str << '\n';
    cout << fin << '\n';
    cout << ans << '\n';

    return 0;
}