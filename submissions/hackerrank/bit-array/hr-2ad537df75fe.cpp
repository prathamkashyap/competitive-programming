#include <iostream>
using namespace std;

int main() {
    unsigned int N, S, P, Q, mod;
    cin >> N >> S >> P >> Q;
    
    mod = 1U << 31;  // 2^31
    unsigned int prev = S;
    int numDistinct = 1;
    
    for (int i = 1; i < N; i++) {
        S = (S * P + Q) % mod;
        numDistinct += (S != prev) ? 1 : 0;
        prev = S;
    }
    
    cout << numDistinct;
    return 0;
}
