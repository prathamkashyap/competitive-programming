#include <iostream>
#include <algorithm>
using namespace std;

bool isPalindrome(const string& s) {
    int i = 0, j = (int)s.size() - 1;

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

        if (!isPalindrome(s)) {
            cout << s << '\n';
            continue;
        }

        bool found = false;

        while (next_permutation(s.begin(), s.end())) {
            if (!isPalindrome(s)) {
                cout << s << '\n';
                found = true;
                break;
            }
        }

        if (!found)
            cout << -1 << '\n';
    }

    return 0;
}