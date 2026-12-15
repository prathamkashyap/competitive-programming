#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	int T;
	cin >> T;
	
    int N;
	while (T--) {
	    cin >> N;
	    
	    vector<ll> A(N + 1);
	    for (int i=1; i <= N; i++) {
	        cin >> A[i];
	    }
	    
	    vector<ll> dp(N + 1, 0);
	    
	    ll best = 1;
	    ll ans = 0;
	    
	    for (int j = 2; j <= N; j++) {
	        dp[j] = A[j] - j + best;
	        ans = max(ans, dp[j]);
	        best = max(best, dp[j] + j);
	    }
	    
	    cout << ans << '\n';
	    
	}

    return 0;
}
