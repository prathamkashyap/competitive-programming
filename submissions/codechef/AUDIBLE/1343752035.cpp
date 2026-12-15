#include <iostream>

using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int X;
        cin >> X;

        if (X >= 67 && X <= 45000)
            cout << "YES\n";
        else
            cout << "NO\n";
    }

    return 0;
}