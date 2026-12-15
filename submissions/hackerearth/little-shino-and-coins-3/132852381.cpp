#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> k;

    string s;
    cin >> s;

    vector<int> freq(26, 0);

    int left = 0;
    int distinct = 0;
    long long ans = 0;

    for (int right = 0; right < (int)s.size(); right++) {
        int c = s[right] - 'a';

        if (freq[c] == 0) {
            distinct++;
        }
        freq[c]++;

        while (distinct > k) {
            int x = s[left] - 'a';
            freq[x]--;

            if (freq[x] == 0) {
                distinct--;
            }

            left++;
        }

        if (distinct == k) {
            int temp = left;

            while (freq[s[left] - 'a'] > 1) {
                freq[s[left] - 'a']--;
                left++;
            }

            ans += left - temp + 1;
        }
    }

    cout << ans << '\n';

    return 0;
}