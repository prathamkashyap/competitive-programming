/*
-------------------------------------------------------
Problem 3414. Maximum Score of Non-overlapping Intervals

Approach : Dynamic Programming + Binary Search
Pattern  : Weighted Interval Scheduling

Time      : O(n log n)
Aux Space : O(n)

Key Insight:
At every interval, either skip it or select it and
jump to the first interval starting strictly after
its ending point.

Among equal scores, retain the lexicographically
smallest original-index list.

-------------------------------------------------------
*/

#include <algorithm>
#include <vector>
using namespace std;

class Solution {
    struct Interval {
        int l, r, w, id;
    };

    struct State {
        long long score;
        vector<int> ids;
    };

    vector<Interval> a;
    vector<vector<State>> dp;
    int n;

    int nextInterval(int end) {
        int low = 0;
        int high = n;

        while (low < high) {
            int mid = low + (high - low) / 2;

            if (a[mid].l <= end) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }

        return low;
    }

    State dfs(int i, int left) {
        if (i == n || left == 0) {
            return {0, {}};
        }

        if (dp[i][left].score != -1) {
            return dp[i][left];
        }

        State skip = dfs(i + 1, left);

        int next = nextInterval(a[i].r);
        State take = dfs(next, left - 1);

        take.score += a[i].w;
        take.ids.push_back(a[i].id);

        sort(take.ids.begin(), take.ids.end());

        if (take.score > skip.score) {
            return dp[i][left] = take;
        }

        if (take.score < skip.score) {
            return dp[i][left] = skip;
        }

        if (take.ids < skip.ids) {
            return dp[i][left] = take;
        }

        return dp[i][left] = skip;
    }

public:
    vector<int> maximumWeight(vector<vector<int>>& intervals) {
        vector<vector<int>> vorellixan = intervals;

        n = vorellixan.size();
        a.clear();

        for (int i = 0; i < n; i++) {
            a.push_back({
                vorellixan[i][0],
                vorellixan[i][1],
                vorellixan[i][2],
                i
            });
        }

        sort(a.begin(), a.end(), [](const Interval& x, const Interval& y) {
            if (x.l != y.l) {
                return x.l < y.l;
            }

            if (x.r != y.r) {
                return x.r < y.r;
            }

            return x.id < y.id;
        });

        dp.assign(n, vector<State>(5, {-1, {}}));

        return dfs(0, 4).ids;
    }
};