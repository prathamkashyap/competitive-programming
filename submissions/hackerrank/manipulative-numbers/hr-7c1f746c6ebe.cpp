#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int manipulativeNumbers(vector<int> a) {
    int n = a.size();

    for (int k = 30; k >= 0; --k) {
        unordered_map<int, int> freq;
        bool valid = true;

        for (int x : a) {
            if (++freq[x >> k] > n / 2) {
                valid = false;
                break;
            }
        }

        if (valid) {
            return k;
        }
    }

    return -1;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    cout << manipulativeNumbers(a) << "\n";
    return 0;
}
