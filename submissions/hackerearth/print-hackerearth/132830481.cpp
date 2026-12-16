#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    string s;
    cin >> s;

    vector<int> freq(26, 0);

    for (char c : s) {
        freq[c - 'a']++;
    }

    string target = "hackerearth";
    vector<int> required(26, 0);

    for (char c : target) {
        required[c - 'a']++;
    }

    int ans = INT_MAX;

    for (int i = 0; i < 26; i++) {
        if (required[i] > 0) {
            ans = min(ans, freq[i] / required[i]);
        }
    }

    cout << ans << '\n';

    return 0;
}