#include <iostream>
#include <string>

using namespace std;

bool isVowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' ||
           c == 'o' || c == 'u';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        string s;
        int q;
        cin >> s >> q;

        for (char &c : s) {
            if (q > 0 && isVowel(c)) {
                ++c;
                --q;
            }
        }

        cout << s << '\n';
    }

    return 0;
}