#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

string process_string(string s) {
    int n = s.size(), ans = 0;

    for (int i = 0; i < n; i++) {
        int l = i, r = i;

        while (l >= 0 && r < n && s[l] == s[r]) {
            int len = r - l + 1;

            if (len > 1 && s.find(s.substr(l, len), r + 1) != string::npos)
                ans = max(ans, len);

            l--;
            r++;
        }

        l = i;
        r = i + 1;

        while (l >= 0 && r < n && s[l] == s[r]) {
            int len = r - l + 1;

            if (len > 1 && s.find(s.substr(l, len), r + 1) != string::npos)
                ans = max(ans, len);

            l--;
            r++;
        }
    }

    if (ans == 0)
        return "NO";

    return "YES\n" + to_string(ans);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    cout << process_string(s) << '\n';

    return 0;
}