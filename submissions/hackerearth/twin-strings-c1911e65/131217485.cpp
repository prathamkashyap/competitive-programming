#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        string S;

        cin >> N >> S;

        unordered_map<int, long long> freq;

        int mask = 0;
        long long ans = 0;

        // Empty prefix
        freq[0] = 1;

        for (char c : S) {
            int bit = c - 'a';

            // Toggle parity of this character
            mask ^= (1 << bit);

            // Every previous identical mask forms a twin substring
            ans += freq[mask];

            freq[mask]++;
        }

        cout << ans << '\n';
    }

    return 0;
}