#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        string all;
        for (int i = 0; i < n; i++) {
            string s;
            cin >> s;
            all += s;
        }
        sort(all.begin(), all.end(), greater<char>());
        cout << all << "\n";
    }
    return 0;
}