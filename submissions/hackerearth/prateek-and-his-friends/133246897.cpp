#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    long long x;
    cin >> n >> x;

    vector<long long> cost(n);
    for (int i = 0; i < n; ++i) {
        cin >> cost[i];
    }

    long long current_sum = 0;
    int left = 0;
    bool found = false;

    for (int right = 0; right < n; ++right) {
        current_sum += cost[right];

        while (current_sum > x && left <= right) {
            current_sum -= cost[left];
            ++left;
        }

        if (current_sum == x) {
            found = true;
            break;
        }
    }

    cout << (found ? "YES\n" : "NO\n");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}