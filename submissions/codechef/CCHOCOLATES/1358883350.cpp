#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin>>t;
    while(t--)
    {
        int x,y,z;
        cin>>x>>y>>z;
        // your code goes here
        
        int totalMoney = 5*x + 10*y;
        int buyableChocolates = totalMoney / z;
        cout << buyableChocolates << endl;
    }
	

}
