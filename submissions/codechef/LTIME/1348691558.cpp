#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    
    while (t--) {
        int n;
        cin >> n;
        
        if (n >= 1 && n <= 4) cout << "YES\n";
        else cout << "NO\n";
    }
    
    return 0;
}