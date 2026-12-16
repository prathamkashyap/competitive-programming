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
        int K;
        cin >> N >> K;

        vector<int> A(N);
        vector<long long> B(N);

        for (int &x : A) {
            cin >> x;
        }

        for (long long &x : B) {
            cin >> x;
        }

        long long answer = 0;

        // Case 1:
        // Every selected A[i] is a submask of K.
        // Therefore their OR is guaranteed to be <= K.
        long long current = 0;

        for (int i = 0; i < N; ++i) {
            if ((A[i] & ~K) == 0) {
                current += B[i];
            }
        }

        answer = max(answer, current);

        // Bits that are 0 in K and are above the current bit.
        int zeroAbove = 0;

        // Try the highest differing bit j.
        for (int j = 29; j >= 0; --j) {
            if ((K & (1 << j)) != 0) {
                int forbidden = zeroAbove | (1 << j);

                current = 0;

                for (int i = 0; i < N; ++i) {
                    if ((A[i] & forbidden) == 0) {
                        current += B[i];
                    }
                }

                answer = max(answer, current);
            } else {
                zeroAbove |= (1 << j);
            }
        }

        cout << answer << '\n';
    }

    return 0;
}