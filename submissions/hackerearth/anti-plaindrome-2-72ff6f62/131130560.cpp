#include <iostream>
#include <algorithm>
using namespace std;

bool palindrome(const string& s) {
    int i = 0, j = s.size() - 1;

    while (i < j) {
        if (s[i] != s[j])
            return false;
        i++;
        j--;
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        string s;
        cin >> s;

        sort(s.begin(), s.end());

        if (palindrome(s))
            cout << -1 << '\n';
        else
            cout << s << '\n';
    }

    return 0;
}