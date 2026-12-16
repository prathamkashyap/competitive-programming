#include <iostream>
#include <string>
#include <array>

using namespace std;

using ll = long long;

ll solve(const string& s, const string& q) {
    array<bool, 256> need{};
    array<int, 256> cnt{};

    for (char c : q)
        need[(unsigned char)c] = true;

    int needCnt = q.size();
    int got = 0;
    int l = 0;
    ll ans = 0;

    for (int r = 0; r < (int)s.size(); ++r) {
        unsigned char c = s[r];

        if (need[c]) {
            if (cnt[c] == 0)
                ++got;

            ++cnt[c];
        }

        while (got == needCnt) {
            unsigned char x = s[l];

            if (need[x]) {
                --cnt[x];

                if (cnt[x] == 0)
                    --got;
            }

            ++l;
        }

        ans += l;
    }

    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string s;
        int q;

        cin >> s;
        cin >> q;

        while (q--) {
            string qstr;
            cin >> qstr;

            cout << solve(s, qstr) << '\n';
        }
    }

    return 0;
}