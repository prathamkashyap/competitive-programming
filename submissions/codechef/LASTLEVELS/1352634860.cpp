#include <bits/stdc++.h>
using namespace std;

int main() {
	int T;
	cin >> T;
	
	while (T--) {
	    int X, Y, Z;
	    cin >> X >> Y >> Z;
	    
	    int breaks = X / 3;
	    if (X % 3 == 0) breaks--;
	    
	    cout << X*Y + Z*breaks << '\n';
	}

}
