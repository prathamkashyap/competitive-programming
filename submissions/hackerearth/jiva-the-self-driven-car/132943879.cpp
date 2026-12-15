#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

struct Passenger {
    int s, e, id;
    bool operator<(const Passenger& other) const {
        if (s != other.s) return s < other.s;
        return id < other.id;
    }
};

void solve() {
    int n, m;
    if (!(cin >> n >> m)) return;
    
    vector<Passenger> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i].s >> p[i].e;
        p[i].id = i;
    }
    
    sort(p.begin(), p.end());
    
    int occupancy[100] = {0};
    bool was_full = false;
    
    for (int i = 0; i < n; ++i) {
        if (m == 0) {
            was_full = true;
            continue;
        }
        if (p[i].s == p[i].e) continue;
        
        bool can_board = true;
        for (int k = p[i].s; k < p[i].e; ++k) {
            if (occupancy[k] >= m) {
                can_board = false;
                break;
            }
        }
        
        if (can_board) {
            for (int k = p[i].s; k < p[i].e; ++k) {
                occupancy[k]++;
            }
        } else {
            was_full = true;
        }
    }
    
    double revenue = 0.0;
    for (int k = 0; k < 100; ++k) {
        int c = occupancy[k];
        if (c == 1) {
            revenue += 10.0;
        } else if (c == 2) {
            revenue += 19.0;
        } else if (c >= 3) {
            revenue += c * 9.3;
        }
    }
    
    cout << llround(revenue);
    if (was_full) {
        cout << " Cab was full";
    }
    cout << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    if (cin >> t) {
        while (t--) solve();
    }
    return 0;
}
