#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        long long K;
        cin >> N >> K;

        vector<long long> A(N);
        for (long long &x : A) {
            cin >> x;
        }

        vector<long long> prefix(N + 1, 0);
        vector<long long> suffix(N + 1, 0);

        for (int i = 0; i < N; ++i) {
            prefix[i + 1] = prefix[i] | A[i];
        }

        for (int i = N - 1; i >= 0; --i) {
            suffix[i] = suffix[i + 1] | A[i];
        }

        long long answer = 0;

        for (int i = 0; i < N; ++i) {
            long long others = prefix[i] | suffix[i + 1];
            long long candidate = (A[i] + K) | others;

            answer = max(answer, candidate);
        }

        cout << answer << '\n';
    }

    return 0;
}