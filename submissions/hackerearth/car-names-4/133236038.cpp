#include <iostream>
#include <string>

using namespace std;

bool isValidName(const string& s) {
    int len = s.size();
    if (len % 3 != 0) return false;

    int n = len / 3;
    char c1 = s[0];
    char c2 = s[n];
    char c3 = s[2 * n];

    // Must be three distinct characters
    if (c1 == c2 || c2 == c3 || c1 == c3) {
        return false;
    }

    // Verify each block of length n consists solely of its respective character
    for (int i = 0; i < n; ++i) {
        if (s[i] != c1 || s[n + i] != c2 || s[2 * n + i] != c3) {
            return false;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            string name;
            cin >> name;
            cout << (isValidName(name) ? "OK\n" : "Not OK\n");
        }
    }
    return 0;
}
