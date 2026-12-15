#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool canFormPalindrome(const string& s, int len, int k) {
    int n = static_cast<int>(s.size());
    if (len < k || len > n) return false;

    int needed_pairs = k / 2;
    int freq[26] = {0};

    auto check_window = [&]() -> bool {
        int pairs = 0;
        for (int c = 0; c < 26; ++c) {
            pairs += freq[c] / 2;
        }
        if (pairs < needed_pairs) return false;
        if (k % 2 == 1) {
            // Need at least 1 extra character besides the needed_pairs * 2 characters
            return (len - 2 * needed_pairs) >= 1;
        }
        return true;
    };

    for (int i = 0; i < len; ++i) {
        ++freq[s[i] - 'a'];
    }
    if (check_window()) return true;

    for (int i = len; i < n; ++i) {
        ++freq[s[i] - 'a'];
        --freq[s[i - len] - 'a'];
        if (check_window()) return true;
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    if (!(cin >> s)) return 0;

    int t;
    cin >> t;

    int n = static_cast<int>(s.size());
    while (t--) {
        int k;
        cin >> k;

        if (k > n) {
            cout << -1 << '\n';
            continue;
        }

        int lo = k, hi = n, ans = -1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (canFormPalindrome(s, mid, k)) {
                ans = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
