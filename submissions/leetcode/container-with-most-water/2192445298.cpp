/*
-------------------------------------------------------
Problem 11. Container With Most Water

Approach : Two Pointers
Pattern  : Array, Two Pointers

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Start with the widest container using the leftmost and
rightmost lines. Since the area is limited by the shorter
line, moving the taller line cannot increase the area
because the width decreases. Therefore, always move the
pointer pointing to the shorter line.

-------------------------------------------------------
*/

class Solution {
public:
    int maxArea(vector<int>& height) {
        int left = 0;
        int right = height.size() - 1;
        int maxArea = 0;

        while (left < right) {
            int area = (right - left) *
                       min(height[left], height[right]);

            maxArea = max(maxArea, area);

            if (height[left] < height[right])
                left++;
            else
                right--;
        }

        return maxArea;
    }
};