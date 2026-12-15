#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    
	int N, X, Y;
    
    while (T--) {
    	cin >> N >> X >> Y;
    	
    	if (N <= 3) {
    	    cout << N * X << endl;
    	}
    	else {
    	    cout << 3 * X + (N-3) * Y << endl;
    	}
    }
	
    return 0;
}
