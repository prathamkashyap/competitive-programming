#include <bits/stdc++.h>
using namespace std;

int main() {
    int t, disposable_price, cloth_price;
    cin >> t;

    while (t--) {
        cin >> disposable_price >> cloth_price;

        if ((100 * disposable_price) < (10 * cloth_price)) {
            cout << "Disposable" << endl;
        } else {
            cout << "Cloth" << endl;
        }
    }

    return 0;
}
