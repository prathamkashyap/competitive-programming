#include <bits/stdc++.h>
using namespace std;

int main() {
	int T;
	cin >> T;
	
	while (T--) {
	    int N, K, M;
	    cin >> N >> K >> M;
	    
	    int bagCapacity = K*M;
	    int bagCount = 0;
	    
	    while (N > 0) {
	        N -= bagCapacity;
	        bagCount++;
	    }
	    
	    cout << bagCount << '\n';
	}

}
