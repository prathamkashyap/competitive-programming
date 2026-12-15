/*
-------------------------------------------------------
Problem 435. Non-overlapping Intervals

Approach : Greedy + Sorting
Pattern  : Intervals, Greedy, Activity Selection

Time      : O(n log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Instead of minimizing removals directly, maximize the
number of intervals we can keep.

Sort intervals by their end time. Always keep the
interval that ends earliest because it leaves the most
space for future intervals.

If the current interval starts at or after the end of
the last kept interval, keep it.

Otherwise, remove the current interval.

Answer = total intervals - intervals kept.

-------------------------------------------------------
*/

class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        int n = intervals.size();

        sort(intervals.begin(), intervals.end(),
            [](const vector<int>& a, const vector<int>& b) {
                return a[1] < b[1];
            });

        int kept = 1;
        int previousEnd = intervals[0][1];

        for (int i=1; i<n; i++) {
            if (intervals[i][0] >= previousEnd) {
                kept++;
                previousEnd = intervals[i][1];
            }
        }

        return n - kept;
    }
};