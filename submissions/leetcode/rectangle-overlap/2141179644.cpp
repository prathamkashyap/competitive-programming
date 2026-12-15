/*
-------------------------------------------------------
Problem 836. Rectangle Overlap

Approach : Coordinate Geometry
Pattern  : Interval Overlap, Geometry

Time      : O(1)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Two rectangles overlap with positive area only when
their projections overlap on both the X-axis and
the Y-axis.

For X:
rec1[0] < rec2[2] && rec2[0] < rec1[2]

For Y:
rec1[1] < rec2[3] && rec2[1] < rec1[3]

All four conditions must be true.

-------------------------------------------------------
*/

class Solution {
public:
    bool isRectangleOverlap(vector<int>& rec1, vector<int>& rec2) {
        return rec1[0] < rec2[2] &&
               rec2[0] < rec1[2] &&
               rec1[1] < rec2[3] &&
               rec2[1] < rec1[3];
    }
};