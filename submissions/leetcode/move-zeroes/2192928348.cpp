/*
-------------------------------------------------------
Problem 283. Move Zeroes

Approach : Two Pointers
Pattern  : In-place Array Manipulation

Time      : O(n)
Aux Space : O(1)

-------------------------------------------------------
*/

class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int left = 0;

        for (int right = 0; right < nums.size(); right++) {
            if (nums[right] != 0) {
                swap(nums[left], nums[right]);
                left++;
            }
        }
    }
};