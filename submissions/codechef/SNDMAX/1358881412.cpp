#include <bits/stdc++.h>
using namespace std;

int main() {
	// your code goes here
    int t;
    cin >> t;
    
    while (t--) {
        int x, y, z;
        cin >> x >> y >> z;
        
        // int largest = max({x,y,z});
        
        // if ((x >= y) && (x >= z))
        //     largest = x;
        
        // if ((y >= x) && (y >= z))
        //     largest = y;
            
        // if ((z >= x) && (z >= y))
        //     largest = z;
        
        vector<int> arr = {x, y, z};
        sort(arr.begin(), arr.end());
        
        cout << arr[1] << endl;
    }
}
