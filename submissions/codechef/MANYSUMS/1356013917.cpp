#include <iostream>

using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--)
    {
        int L, R;
        cin >> L >> R;
        cout << 2 * (R - L) + 1 << endl;
    }
    return 0;
}