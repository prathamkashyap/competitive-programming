#include <bits/stdc++.h>
using namespace std;

int main() {
	int t;
	cin >> t;
	
	while (t--) {
	    int n;
	    cin >> n;
	    
	    int m = n, totalSum = 0;
	    
	    while (m != 0) {
	        totalSum += m % 10;
	        m /= 10;
	    }
	    
	    cout << totalSum << '\n';
	}

}
