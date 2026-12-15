#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int A, B, X, Y;
        cin >> A >> B >> X >> Y;

        if (B > A) {
            cout << ((B - A <= X) ? "YES\n" : "NO\n");
        } else if (B < A) {
            cout << ((A - B <= Y) ? "YES\n" : "NO\n");
        } else {
            cout << "YES\n";
        }
    }

    return 0;
}