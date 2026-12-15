#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

string process_string(string s) {
    int n = s.size(), ans = 0;

    for (int i = 0; i < n; ++i) {
        for (int len = 2; i + len <= n; ++len) {
            string x = s.substr(i, len);
            reverse(x.begin(), x.end());

            if (s.find(x) != string::npos)
                ans = max(ans, len);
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