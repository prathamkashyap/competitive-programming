#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int A, B, C;
        cin >> A >> B >> C;

        if (max(A, C) <= B)
            cout << "Yes\n";
        else
            cout << "No\n";
    }

    return 0;
}