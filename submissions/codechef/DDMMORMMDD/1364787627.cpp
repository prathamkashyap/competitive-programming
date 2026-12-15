#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin>>t;
    while(t--){
        string s;
        cin>>s;
        int x = (s[0] - '0') * 10 + (s[1] - '0');
        int y = (s[3] - '0') * 10 + (s[4] - '0');
        if (x <= 12 and y <= 12)
            cout << "BOTH" << '\n';
        else if (y <= 12)
            cout << "DD/MM/YYYY" << '\n';
        else
            cout << "MM/DD/YYYY" << '\n';
    }

}
