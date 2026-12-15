#include <iostream>
using namespace std;

int solve() {
    int N;
    cin >> N;
    
    int answer = 0;
    
    for (int i=0; i<N; i++) {
        int x;
        cin >> x;
        
        if (x != 0)
            answer = i;
    }
    
    return answer;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    cin >> T;
    
    while (T--) {
        cout << solve() << '\n';
    }
    
    return 0;
}