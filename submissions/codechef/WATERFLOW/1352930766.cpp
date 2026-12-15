#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define fi first
#define se second
ll n;
void solve(){
	ll w,x,y,z;cin >> w >> x >> y >> z;
	if(w+y*z>x) cout << "overflow\n";
	else if(w+y*z==x) cout << "filled\n";
	else cout << "unfilled\n";
}
int main(){
	ios::sync_with_stdio(false);cin.tie(0);
	int t;cin >> t;while(t--) solve();
}