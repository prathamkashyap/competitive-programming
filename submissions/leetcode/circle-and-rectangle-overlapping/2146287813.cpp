/*
-------------------------------------------------------
Problem 1401. Circle and Rectangle Overlapping

Approach : Closest Point / Coordinate Geometry
Pattern  : Geometry, Distance, Clamping

Time      : O(1)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Find the point in the rectangle that is closest to the
circle's center.

Clamp xCenter to [x1, x2] and yCenter to [y1, y2].
Then calculate the squared distance between this closest
point and the circle's center.

If the squared distance is <= radius^2, the circle and
rectangle overlap.

-------------------------------------------------------
*/

class Solution {
public:
    bool checkOverlap(int radius, int xCenter, int yCenter,
                      int x1, int y1, int x2, int y2) {
        
        int closestX = max(x1, min(xCenter, x2));
        int closestY = max(y1, min(yCenter, y2));

        int dx = xCenter - closestX;
        int dy = yCenter - closestY;

        return dx * dx + dy * dy <= radius * radius;
    }
};