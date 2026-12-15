#include <bits/stdc++.h>
using namespace std;

int main() {
	int T;
	cin >> T;
	
	while (T--) {
	    int D, L, R;
	    cin >> D >> L >> R;
	    
	    if (D < L) cout << "Too Early\n";
	    else if (D >= L && D<=R) cout << "Take second dose now\n";
	    else cout << "Too Late\n";
	}
	
	return 0;
}
