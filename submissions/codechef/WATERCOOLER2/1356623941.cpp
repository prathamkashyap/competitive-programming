#include <iostream>
using namespace std;

int solve() {
    long long X, Y;
    cin >> X >> Y;
    
    return (Y - 1) / X;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    cin >> T;
    
    while (T--) {
        cout << solve() << '\n';
    }
    
    return 0;
}