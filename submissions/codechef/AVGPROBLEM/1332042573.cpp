#include <iostream>
using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int A, B, C;
        cin >> A >> B >> C;

        cout << (A + B > 2 * C ? "YES" : "NO") << '\n';
    }

    return 0;
}