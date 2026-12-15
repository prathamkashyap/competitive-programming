#include <bits/stdc++.h>
using namespace std;

int main() {
	int T;
	cin >> T;
	
	int X1, Y1, X2, Y2;
	int n1, n2, n3, n4;
	
	while (T--) {
	    cin >> X1 >> Y1 >> X2 >> Y2;
	    
	    n1 = X1 + Y1;
	    n2 = X2 + Y2;
	    n3 = X1 - Y1;
	    n4 = X2 - Y2;
	    
	    if (n1 % 2 != n2 % 2) {
	        cout << -1 << endl;
	    }
	    
	    else if (n1 == n2 || n3 == n4) {
	        cout << 1 << endl;
	    }
	    
	    else {
	        cout << 2 << endl;
	    }
	}
    
    return 0;
}
