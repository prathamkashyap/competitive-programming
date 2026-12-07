#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int minDeletionsForTarget(const string& s, const string& target) {
    int n = s.size();
    int j = n - 1;

    // 1. Find the second digit of target from the right
    while (j >= 0 && s[j] != target[1]) {
        --j;
    }
    if (j < 0) return 1e9; // Target impossible

    // 2. Find the first digit of target to the left of j
    int i = j - 1;
    while (i >= 0 && s[i] != target[0]) {
        --i;
    }
    if (i < 0) return 1e9; // Target impossible

    // Total characters deleted after index i, excluding s[j]
    return n - i - 2;
}

void solve() {
    string s;
    cin >> s;

    vector<string> targets = {"00", "25", "50", "75"};
    int ans = 1e9;

    for (const string& t : targets) {
        ans = min(ans, minDeletionsForTarget(s, t));
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
