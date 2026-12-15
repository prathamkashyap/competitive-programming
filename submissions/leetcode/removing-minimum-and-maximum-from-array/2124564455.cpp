/*
-------------------------------------------------------
Problem 2091. Removing Minimum and Maximum From Array

Approach : Greedy + Position Analysis
Pattern  : Array / Two Pointers

Time      : O(n)
Aux Space : O(1)

Key Insight:
Find the indices of the minimum and maximum elements.
Let l = min(minIndex, maxIndex) and r = max(minIndex, maxIndex).

The minimum number of removals is the minimum of:
1. Remove both from the left        -> r + 1
2. Remove both from the right       -> n - l
3. Remove left for one and right
   for the other                     -> (l + 1) + (n - r)

-------------------------------------------------------
*/

class Solution {
public:
    int minimumDeletions(vector<int>& nums) {
        int n = nums.size();

        int minIndex = 0;
        int maxIndex = 0;

        for (int i = 1; i < n; i++) {
            if (nums[i] < nums[minIndex])
                minIndex = i;

            if (nums[i] > nums[maxIndex])
                maxIndex = i;
        }

        int l = min(minIndex, maxIndex);
        int r = max(minIndex, maxIndex);

        int removeLeft = r + 1;
        int removeRight = n - l;
        int removeBoth = (l + 1) + (n - r);

        return min({removeLeft, removeRight, removeBoth});
    }
};