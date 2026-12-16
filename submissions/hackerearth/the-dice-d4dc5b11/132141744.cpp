#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    if (s.back() == '6') {
        cout << -1 << '\n';
        return 0;
    }

    int ans = 0;

    for (char c : s) {
        if (c >= '1' && c <= '5')
            ++ans;
        else if (c != '6') {
            cout << -1 << '\n';
            return 0;
        }
    }

    cout << ans << '\n';

    return 0;
}