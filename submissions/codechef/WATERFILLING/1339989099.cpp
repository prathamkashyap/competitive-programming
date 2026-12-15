#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int b1, b2, b3;
        cin >> b1 >> b2 >> b3;

        int emptyBottles = (b1 == 0) + (b2 == 0) + (b3 == 0);

        if (emptyBottles >= 2)
            cout << "Water filling time\n";
        else
            cout << "Not now\n";
    }

    return 0;
}