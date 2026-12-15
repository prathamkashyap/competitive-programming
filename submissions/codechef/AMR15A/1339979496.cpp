#include <bits/stdc++.h>
using namespace std;

int main() {
	int N;
	cin >> N;
	
	vector<int> weaponCount(N);
	int odd = 0, even = 0;
	
	for (int i=0; i<N; i++) {
	    cin >> weaponCount[i];
	    
	    if (weaponCount[i] % 2 == 0)
	        even++;
	       
	   else
	       odd++;
	}
	
	if (even > odd)
	    cout << "READY FOR BATTLE" << endl;
	else
	    cout << "NOT READY" << endl;
    
    return 0;
}
