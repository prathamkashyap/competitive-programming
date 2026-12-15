#include <iostream>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    if (!(cin >> n)) return;

    long long max_bob = -1;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        max_bob = max(max_bob, x);
    }

    long long max_alice = -1;
    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        max_alice = max(max_alice, x);
    }

    if (max_bob > max_alice) {
        cout << "Bob\n";
    } else if (max_alice > max_bob) {
        cout << "Alice\n";
    } else {
        cout << "Tie\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }

    return 0;
}
