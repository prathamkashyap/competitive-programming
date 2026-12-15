#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long A, X, B, Y;
        cin >> A >> X >> B >> Y;

        if (A * Y > B * X) {
            cout << "ALICE\n";
        } else if (A * Y < B * X) {
            cout << "BOB\n";
        } else {
            cout << "EQUAL\n";
        }
    }

    return 0;
}