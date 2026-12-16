#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        string s;

        cin >> n >> s;

        int cnt[26] = {};
        int ans = 0;

        for (char c : s)
            cnt[c - 'a']++;

        for (int i = 0; i < 26; i++)
            ans += cnt[i] / 2;

        cout << ans << '\n';
    }

    return 0;
}