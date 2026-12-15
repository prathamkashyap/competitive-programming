#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>

using namespace std;

pair<long long, int> solveDP(const vector<int>& a, int penalty) {
    const long long NEG = -(1LL << 60);

    // {score, number of selected positions}
    //
    // dp0 = best result when current position is NOT selected
    // dp1 = best result when current position IS selected

    pair<long long, int> dp0 = {0, 0};
    pair<long long, int> dp1 = {NEG, 0};

    for (int x : a) {
        // Do not select current position.
        pair<long long, int> ndp0;

        if (dp0.first > dp1.first ||
            (dp0.first == dp1.first &&
             dp0.second >= dp1.second)) {
            ndp0 = dp0;
        } else {
            ndp0 = dp1;
        }

        // Select current position.
        // Previous position must not be selected.
        pair<long long, int> ndp1 = {
            dp0.first + x + penalty,
            dp0.second + 1
        };

        dp0 = ndp0;
        dp1 = ndp1;
    }

    // For equal scores, prefer the solution with MORE selected positions.
    if (dp0.first > dp1.first ||
        (dp0.first == dp1.first &&
         dp0.second >= dp1.second)) {
        return dp0;
    }

    return dp1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int N;
        cin >> N;

        vector<int> a(N);
        int ones = 0;

        for (int i = 0; i < N; ++i) {
            cin >> a[i];
            ones += a[i];
        }

        // No subarray of size > 1 exists.
        if (N == 1) {
            cout << 0 << '\n';
            continue;
        }

        // Already valid.
        if (ones == 0 || ones == N) {
            cout << 0 << '\n';
            continue;
        }

        // Impossible to place all ones without adjacency.
        if (ones > (N + 1) / 2) {
            cout << -1 << '\n';
            continue;
        }

        /*
            We want exactly 'ones' selected positions.

            For penalty P:

                score =
                    number of original 1s retained
                    + P * number of selected positions

            As P increases, the optimal number of selected
            positions never decreases.

            Find the smallest P for which the optimal solution
            contains at least 'ones' positions.
        */

        int low = -N - 1;
        int high = N + 1;

        while (low + 1 < high) {
            int mid = low + (high - low) / 2;

            pair<long long, int> cur = solveDP(a, mid);

            if (cur.second >= ones) {
                high = mid;
            } else {
                low = mid;
            }
        }

        /*
            At 'high', the Lagrangian optimum reaches the
            required cardinality.

            If:

                score = kept + high * selected

            then for exactly 'ones' selected positions:

                maximum kept
                    = score - high * ones
        */

        pair<long long, int> result = solveDP(a, high);

        long long maximumKept =
            result.first - 1LL * high * ones;

        long long answer = ones - maximumKept;

        cout << answer << '\n';
    }

    return 0;
}