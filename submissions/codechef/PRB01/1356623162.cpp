#include <iostream>
using namespace std;

bool isPrime(int N) {
    if (N < 2) {
        return false;
    }
    
    for (int i=2; i*i <= N; i++) {
        if (N % i == 0) {
            return false;
        }
    }
    
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    cin >> T;
    
    while (T--) {
        int N;
        cin >> N;
        
        if (isPrime(N)) {
            cout << "yes\n";
        } else {
            cout << "no\n";
        }
    }
    
    return 0;
}