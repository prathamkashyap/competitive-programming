#include <iostream>
using namespace std;

int findScore(int dice1, int dice2, int dice3) {
    int score = dice1 + dice2 + dice3;
    int minRoll = min(min(dice1, dice2), dice3);
    score -= minRoll;
    return score;
}

int main() {
    int t;
    cin >> t;
    
    while (t--) {
        int a1, a2, a3, b1, b2, b3;
        cin >> a1 >> a2 >> a3 >> b1 >> b2 >> b3;
        
        int aliceScore = findScore(a1, a2, a3);
        int bobScore = findScore(b1, b2, b3);
        
        if (aliceScore > bobScore) {
            cout << "Alice" << endl;
        } else if (aliceScore < bobScore) {
            cout << "Bob" << endl;
        } else {
            cout << "Tie" << endl;
        }
    }
    
    return 0;
}
