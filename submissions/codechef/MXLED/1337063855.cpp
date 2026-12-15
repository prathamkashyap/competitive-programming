#include <bits/stdc++.h>
using namespace std;

int main() {
	// your code goes here
    int N;
    cin >> N;
    
    int totalA = 0;
    int totalB = 0;
    
    int leadA = 0;
    int leadB = 0;
    
    while (N--) {
        int S, T;
        cin >> S >> T;
        
        totalA += S;
        totalB += T;
        
        if (totalA > totalB)
            leadA = max(leadA, totalA - totalB);
            
        else
            leadB = max(leadB, totalB - totalA);
    }
    
    if (leadA > leadB) {
        cout << 1 << " " << leadA << '\n';
    }
    
    else {
        cout << 2 << " " << leadB << '\n';
    }
}
