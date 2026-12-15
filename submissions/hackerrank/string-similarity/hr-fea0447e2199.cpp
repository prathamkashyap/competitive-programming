
#include <iostream>
#include <string>
#include <vector>

using namespace std;

long long stringSimilarity(const string& s) {
    int n = static_cast<int>(s.size());
    vector<int> z(n, 0);

    int left = 0, right = 0;
    long long ans = n;

    for (int i = 1; i < n; i++) {
        if (i <= right) {
            z[i] = min(right - i + 1, z[i - left]);
        }

        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
            z[i]++;
        }

        if (i + z[i] - 1 > right) {
            left = i;
            right = i + z[i] - 1;
        }

        ans += z[i];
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
        cin >> s;

        cout << stringSimilarity(s) << '\n';
    }

    return 0;
}
