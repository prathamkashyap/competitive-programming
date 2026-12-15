#include <iostream>
#include <unordered_map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        unordered_map<long long, long long> freq;
        long long ans = 0;

        for (int i = 1; i <= N; ++i) {
            long long x;
            cin >> x;

            long long key = x ^ i;

            ans += freq[key];
            freq[key]++;
        }

        cout << ans << '\n';
    }

    return 0;
}