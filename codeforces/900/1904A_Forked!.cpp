#include <iostream>
#include <set>
#include <utility>

using namespace std;

void solve() {
    long long a, b;
    cin >> a >> b;
    
    long long xk, yk, xq, yq;
    cin >> xk >> yk >> xq >> yq;
    
    // All 8 possible knight move offsets
    long long dx[8] = {a, a, -a, -a, b, b, -b, -b};
    long long dy[8] = {b, -b, b, -b, a, -a, a, -a};
    
    set<pair<long long, long long>> king_attacks, queen_attacks;
    
    for (int i = 0; i < 8; i++) {
        king_attacks.insert({xk + dx[i], yk + dy[i]});
        queen_attacks.insert({xq + dx[i], yq + dy[i]});
    }
    
    int fork_positions = 0;
    for (const auto& pos : king_attacks) {
        if (queen_attacks.count(pos)) {
            fork_positions++;
        }
    }
    
    cout << fork_positions << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    
    return 0;
}
