#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long l, r, k;
    cin >> l >> r >> k;

    cout << r / k - (l - 1) / k;

    return 0;
}