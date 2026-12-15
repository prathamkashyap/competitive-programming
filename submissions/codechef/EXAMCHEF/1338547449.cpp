#include <bits/stdc++.h>
using namespace std;

int main() {
	int T;
	cin >> T;
	
    while (T--) {
        int X, Y, Z;
        cin >> X >> Y >> Z;
        
        if (X*Y*0.5 < Z) {
            cout << "YES" << '\n';
        }
        else {
            cout << "NO" << '\n';
        }
    }
}
