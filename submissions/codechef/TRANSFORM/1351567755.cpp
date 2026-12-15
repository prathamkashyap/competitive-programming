#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<string> states = {"normal", "huge", "small"};
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        cout << states[n % 3] << '\n';
    }
}
