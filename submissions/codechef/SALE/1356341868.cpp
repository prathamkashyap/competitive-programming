#include <bits/stdc++.h>
using namespace std;

int main() {
	int T;
	cin >> T;
	
	while (T--) {
	    int A, B, C;
	    cin >> A >> B >> C;
	    
	    int ans = A + B + C - min({A,B,C});
	    cout << ans << endl;
	    
	   // int toPay = 0;
	    
	   // if (A >= B || A >= C) {
	   //     toPay += A;
	   // }
	    
	   // if (B >= C || B >= A) {
	   //     toPay += B;
	   // }
	    
	   // if (C >= A || C >= B) {
	   //     toPay += C;
	   // }
	    
	   // if ((A == B || A == C) && (A <= B || A <= C)) {
	   //     toPay -= A;
	   //     cout << toPay << endl;
	   //     continue;
	   // }
	    
	   // if ((B == A || B == C) && (B <= A || B <= C)) {
	   //     toPay -= B;
	   //     cout << toPay << endl;
	   //     continue;
	   // }
	    
	   // if ((C == B || C == A) && (C <= B || C <= A)) {
	   //     toPay -= C;
	   //     cout << toPay << endl;
	   //     continue;
	   // }
	   // cout << toPay << endl;
	}
    
    return 0;
}
