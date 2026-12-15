#include <iostream>

using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int X;
        cin >> X;

        if (X <= 50) {
            cout << "LEFT\n";
        } else {
            cout << "RIGHT\n";
        }
    }

    return 0;
}