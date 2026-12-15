#include <iostream>
#include <string>
using namespace std;

int solve() {
    int N;
    cin >> N;
    
    int start38 = 0;
    int ltime108 = 0;
    
    for (int i=0; i<N; i++) {
        string code;
        cin >> code;
        
        if (code == "START38") {
            start38++;
        } else {
            ltime108++;
        }
    }
    
    cout << start38 << ' ' << ltime108 << '\n';
    
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    cin >> T;
    
    while (T--) {
        solve();
    }
    
    return 0;
}