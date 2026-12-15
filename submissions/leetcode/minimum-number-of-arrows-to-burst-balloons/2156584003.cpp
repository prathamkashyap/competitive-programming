/*
-------------------------------------------------------
Problem 452. Minimum Number of Arrows to Burst Balloons

Approach : Greedy + Sorting
Pattern  : Intervals, Greedy

Time      : O(n log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Sort the balloons by their ending coordinate.

Fire the first arrow at the end of the first balloon.
For every subsequent balloon:
- If its start <= arrowPos, the same arrow bursts it.
- Otherwise, a new arrow is required, so fire it at
  the end of the current balloon.

Placing the arrow at the earliest possible end maximizes
the number of overlapping balloons that can be burst by
the same arrow.

-------------------------------------------------------
*/

class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        if (points.empty())
            return 0;

        sort(points.begin(), points.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        int arrows = 1;
        long long arrowPos = points[0][1];

        for (int i = 1; i < points.size(); i++) {
            if (points[i][0] > arrowPos) {
                arrows++;
                arrowPos = points[i][1];
            }
        }

        return arrows;
    }
};