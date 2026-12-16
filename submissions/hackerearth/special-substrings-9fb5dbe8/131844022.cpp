#include <iostream>
#include <string>

using namespace std;

using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();
    ll ans = 0;

    int i = 0;

    while (i < n) {
        int j = i;

        while (j < n && s[j] == s[i])
            ++j;

        ll len = j - i;
        ans += len * (len + 1) / 2;

        i = j;
    }

    for (int i = 1; i < n - 1; ++i) {
        if (s[i - 1] == s[i + 1] && s[i] != s[i - 1]) {
            int l = i - 1;
            int r = i + 1;

            while (l >= 0 && r < n && s[l] == s[i - 1] && s[r] == s[i + 1]) {
                ++ans;
                --l;
                ++r;
            }
        }
    }

    cout << ans << '\n';

    return 0;
}