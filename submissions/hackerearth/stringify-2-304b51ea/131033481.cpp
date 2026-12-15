#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, c0, c1;
        string s;

        cin >> n >> c0 >> c1;
        cin >> s;

        int need[3] = {c0, c1, n - c0 - c1};
        int cnt[3] = {};

        for (char c : s)
            cnt[c - '0']++;

        int keep = 0;

        for (int i = 0; i < 3; i++)
            keep += min(cnt[i], need[i]);

        int ans = n - keep;
        int used = 0;

        int rem[3] = {need[0], need[1], need[2]};
        int suf[3] = {cnt[0], cnt[1], cnt[2]};

        string res;
        res.reserve(n);

        for (int i = 0; i < n; i++) {
            int cur = s[i] - '0';

            suf[cur]--;

            for (int x = 0; x < 3; x++) {
                if (rem[x] == 0)
                    continue;

                rem[x]--;

                int keepSuf = 0;

                for (int d = 0; d < 3; d++)
                    keepSuf += min(suf[d], rem[d]);

                int lenSuf = n - i - 1;
                int sufChanges = lenSuf - keepSuf;

                int totalChanges =
                    used + (cur != x) + sufChanges;

                if (totalChanges == ans) {
                    res += char('0' + x);

                    used += (cur != x);
                    break;
                }

                rem[x]++;
            }
        }

        cout << ans << '\n';
        cout << res << '\n';
    }

    return 0;
}