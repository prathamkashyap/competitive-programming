#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long W, X, Y, Z;
        cin >> W >> X >> Y >> Z;

        bool possible =
            W == X ||
            W == Y ||
            W == Z ||
            W == X + Y ||
            W == X + Z ||
            W == Y + Z ||
            W == X + Y + Z;

        cout << (possible ? "YES\n" : "NO\n");
    }

    return 0;
}