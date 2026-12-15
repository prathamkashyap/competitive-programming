#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    while (n--) {
        string s;
        cin >> s;
        int len = s.size();
        string res(len, 'a');
        for (int i = 0; i < len; i++) {
            int x = s[i] - 'a';
            int y = s[len - 1 - i] - 'a';
            res[i] = 'a' + (x + y + 1) % 26;
        }
        cout << res << "\n";
    }
    return 0;
}