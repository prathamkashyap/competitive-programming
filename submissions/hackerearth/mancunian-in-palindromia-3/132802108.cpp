
#include <bits/stdc++.h>
using namespace std;

bool isPalindrome(const string& s) {
    int l = 0, r = (int)s.size() - 1;

    while (l < r) {
        if (s[l] != s[r]) {
            return false;
        }
        l++;
        r--;
    }

    return true;
}

bool canMakePalindrome(string s) {
    int n = s.size();

    vector<int> freq(26, 0);

    for (char c : s) {
        freq[c - 'a']++;
    }

    int odd = 0;

    for (int f : freq) {
        odd += (f & 1);
    }

    if (odd > 1) {
        return false;
    }

    if (isPalindrome(s)) {
        return true;
    }

    for (int l1 = 0; l1 < n; l1++) {
        for (int r1 = l1; r1 < n; r1++) {
            reverse(s.begin() + l1, s.begin() + r1 + 1);

            if (isPalindrome(s)) {
                return true;
            }

            for (int l2 = r1 + 1; l2 < n; l2++) {
                for (int r2 = l2; r2 < n; r2++) {
                    reverse(s.begin() + l2, s.begin() + r2 + 1);

                    if (isPalindrome(s)) {
                        return true;
                    }

                    reverse(s.begin() + l2, s.begin() + r2 + 1);
                }
            }

            reverse(s.begin() + l1, s.begin() + r1 + 1);
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, l;
    cin >> n >> l;

    int ans = 0;

    while (n--) {
        string s;
        cin >> s;

        if (canMakePalindrome(s)) {
            ans++;
        }
    }

    cout << ans << '\n';

    return 0;
}
