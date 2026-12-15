#include <iostream>
#include <cstdlib>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int X, Y;
        cin >> X >> Y;

        cout << abs(X - Y) << '\n';
    }

    return 0;
}