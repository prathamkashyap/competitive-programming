/*

-------------------------------------------------------
Problem 11. Container With Most Water

Approach : Two Pointers
Pattern  : Array, Two Pointers

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Start with the widest container (leftmost and rightmost
lines). The area is limited by the shorter line, so moving
the taller line cannot increase the area while the width
decreases. Therefore, always move the pointer pointing to
the shorter line to search for a potentially taller line.

-------------------------------------------------------

*/

class Solution {
public:
    int maxArea(vector<int>& height) {
        int left = 0, right = height.size() - 1, max_area = 0;
        while (left < right) {
            max_area = max(max_area, (right - left) * min(height[left], height[right]));
            if (height[left] < height[right])
                ++left;
            else
                --right;
        }
        return max_area;
    }
};
