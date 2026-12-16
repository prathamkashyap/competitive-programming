#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int p, q;
        cin >> p >> q;

        if (p % 2 == 0 || q % 2 == 0)
            cout << "Ashish\n";
        else
            cout << "Jeel\n";
    }

    return 0;
}