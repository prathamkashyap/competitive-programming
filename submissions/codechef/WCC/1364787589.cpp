#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int X;
        string s;

        cin >> X;
        cin >> s;

        int carlsen = 0, chef = 0;

        for (char ch : s) {
            if (ch == 'C') {
                carlsen += 2;
            } 
            else if (ch == 'N') {
                chef += 2;
            } 
            else {
                carlsen += 1;
                chef += 1;
            }
        }

        if (carlsen > chef)
            cout << 60 * X << '\n';
        else if (carlsen < chef)
            cout << 40 * X << '\n';
        else
            cout << 55 * X << '\n';
    }

    return 0;
}