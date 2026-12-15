#include <bits/stdc++.h>
using namespace std;

int main() {
	int T;
	cin >> T;
	
	while (T--) {
	    int A, B, C, D;
	    cin >> A >> B >> C >> D;
	    
	    if (A > (B+C+D) || B > (A+C+D) || C > (A+B+D) || D > (A+B+C)) {
	        cout << "YES" << endl;
	    }
	    else {
	        cout << "NO" << endl;
	    }
	}

}
