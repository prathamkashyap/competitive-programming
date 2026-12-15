#include <bits/stdc++.h>
using namespace std;

int main() {
	int T;
	cin >> T;
	
	while (T--) {
	    int A, B, X;
	    cin >> A >> B >> X;
	    
	    int wants = B-A;
	    int years = wants/X;
	    if (wants % X != 0) years++;
	    
	    cout << years << '\n';
	}
    return 0;
}
