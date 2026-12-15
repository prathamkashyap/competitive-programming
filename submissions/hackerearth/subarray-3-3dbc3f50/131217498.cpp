#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>

using namespace std;

pair<long long, int> solveDP(const vector<int>& a, int penalty) {
    // State 0: previous position is not selected
    // State 1: previous position is selected
    //
    // Pair = {score, number of selected positions}
    // score = kept original 1s + penalty * selected positions

    const long long NEG = -(1LL << 60);

    pair<long long, int> notSelected = {0, 0};
    pair<long long, int> selected = {NEG, 0};

    for (int x : a) {
        // Current position is not selected.
        // Take the better of the two previous states.
        pair<long long, int> newNotSelected;

        if (notSelected.first > selected.first ||
            (notSelected.first == selected.first &&
             notSelected.second >= selected.second)) {
            newNotSelected = notSelected;
        } else {
            newNotSelected = selected;
        }

        // Current position is selected.
        // Previous position must NOT be selected.
        pair<long long, int> newSelected = {
            notSelected.first + x + penalty,
            notSelected.second + 1
        };

        notSelected = newNotSelected;
        selected = newSelected;
    }

    if (notSelected.first > selected.first ||
        (notSelected.first == selected.first &&
         notSelected.second >= selected.second)) {
        return notSelected;
    }

    return selected;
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

        for (int& x : a) {
            cin >> x;
            ones += x;
        }

        // N = 1: there is no subarray of size > 1.
        if (N == 1) {
            cout << 0 << '\n';
            continue;
        }

        // Already all equal.
        if (ones == 0 || ones == N) {
            cout << 0 << '\n';
            continue;
        }

        // Not enough zero positions to separate all the ones.
        if (ones > (N + 1) / 2) {
            cout << -1 << '\n';
            continue;
        }

        /*
            We need exactly 'ones' non-adjacent positions.

            For a fixed penalty p, maximize:

                kept_original_ones + p * selected_count

            As p increases, the optimal selected_count increases.

            Binary search the smallest p for which the optimal
            independent set contains at least 'ones' positions.
        */

        int low = -1;
        int high = N;

        while (low + 1 < high) {
            int mid = low + (high - low) / 2;

            auto result = solveDP(a, mid);

            if (result.second >= ones) {
                high = mid;
            } else {
                low = mid;
            }
        }

        auto result = solveDP(a, high);

        // Recover the maximum number of original 1s we can keep.
        long long maximumKept = result.first - 1LL * high * ones;

        // Every 1 that isn't kept must be moved.
        long long answer = ones - maximumKept;

        cout << answer << '\n';
    }

    return 0;
}