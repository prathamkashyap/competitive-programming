#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    
    string s;
    cin >> s;
    
    int white = 0;
    
    for (int i=0; i<k; i++) {
        if (s[i] == 'W') {
            white++;
        }
    }
    
    int answer = white;
    
    for (int i=k; i<n; i++) {
        if (s[i-k] == 'W') {
            white--;
        }
        
        if (s[i] == 'W') {
            white++;
        }
        
        answer = min(answer, white);
    }
    
    cout << answer << endl;
    
    return 0;
}