/*

-------------------------------------------------------
Problem 452. Minimum Number of Arrows to Burst Balloons

Approach : Greedy
Pattern  : Interval Scheduling

Time      : O(n log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Sort the balloons by their ending coordinate. Fire an
arrow at the end of the first balloon. As long as the
next balloon starts before or at the current arrow
position, it is burst by the same arrow. Otherwise,
fire a new arrow at the end of the current balloon.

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