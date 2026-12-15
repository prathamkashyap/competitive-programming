#include <bits/stdc++.h>
using namespace std;

int main() {
	int T;
	cin >> T;
	
	while (T--) {
	    int H, X, Y;
	    cin >> H >> X >> Y;
	    
	    int moves = 0;
	    if (H <= 0)  {
	        cout << 0 << endl;
	    } else {
	        if (Y > X) {
	            moves++;
	            H -= Y;
	            
	            if (H <= 0)
	                cout << moves << endl;
	           
	            else {
	                while (H > 0) {
	                    H -= X;
	                    moves++;
	                }
	                cout << moves << endl;
	            }
	        }
	    }
	}
	
	return 0;
}
