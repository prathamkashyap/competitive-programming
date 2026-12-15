#include <bits/stdc++.h>
using namespace std;

int main() {
	int T;
	cin >> T;
	
	while (T--) {
	    int N, M;
	    cin >> N >> M;
	    
	    string A, B;
	    cin >> A >> B;
	    
	    string ans = "";
	    int len = min(M, N);
	    
	    for (int i=0; i<len; i++) {
	        if (A[i] == B[i])
	            ans += A[i];
	       else
	        break;
	    }
	    cout << ans << endl;
	}
    return 0;
}
