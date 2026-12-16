#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

void solve() {
    int n;
    if (!(cin >> n)) return;

    vector<int> arr(n);
    for (int i = 0; i < n; ++i) {
        cin >> arr[i];
    }

    sort(arr.begin(), arr.end());

    int turns = 0;
    int i = 0;
    while (i < n) {
        ++turns;
        if (i + 1 < n && arr[i + 1] == arr[i] + 1) {
            i += 2;
        } else {
            i += 1;
        }
    }

    cout << turns << '\n';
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
