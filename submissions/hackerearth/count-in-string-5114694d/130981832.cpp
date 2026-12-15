#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        string s;
        char k;

        cin >> s;
        cin >> k;

        int count = 0;

        for (char c : s) {
            if (c == k) {
                count++;
            }
        }
        cout << count << '\n';
    }
    return 0;
}