#include <bits/stdc++.h>
using namespace std;

#define _z ios_base::sync_with_stdio(false); cin.tie(NULL);
#define int long long int
#define endl "\n"
#define mod 1000000007
#define pb_ push_back
#define mp_ make_pair
//______________________________z_____________________________

void solve()
{
    int w1, w2, x1, x2, m;
    cin>>w1>>w2>>x1>>x2>>m;
    if(w2-w1<=m*x2 && w2-w1>=m*x1) cout<<1<<endl;
    else cout<<0<<endl;
}

int32_t main()
{
    _z;
    int t=1;
    cin>>t;
    while(t--)
    {
        solve();
    }
}