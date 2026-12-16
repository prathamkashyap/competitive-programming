#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        string s;
        cin >> s;

        vector<int> freq(26, 0);

        for (char c : s)
            freq[c - 'a']++;

        int odd = 0;
        for (int x : freq)
            if (x % 2)
                odd++;

        cout << max(0, odd - 1) << '\n';
    }

    return 0;
}