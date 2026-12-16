#include <iostream>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        long long h, x, z;
        cin >> h >> x >> z;

        if (16 * x * x <= h * z * z) {
            cout << "Rahul\n";
        } else {
            cout << "Raj\n";
        }
    }

    return 0;
}
