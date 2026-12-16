#include <bits/stdc++.h>
using namespace std;

int longestEvenSubarray(const vector<int>& arr) {
    int maxLength = 0;
    int currentLength = 0;

    for (int x : arr) {
        if (x % 2 == 0) {
            currentLength++;
            maxLength = max(maxLength, currentLength);
        } else {
            currentLength = 0;
        }
    }

    return maxLength == 0 ? -1 : maxLength;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        vector<int> arr(n);

        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }

        cout << longestEvenSubarray(arr) << '\n';
    }

    return 0;
}