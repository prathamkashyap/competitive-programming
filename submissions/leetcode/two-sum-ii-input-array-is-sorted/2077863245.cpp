/*

-------------------------------------------------------
Problem 167. Two Sum II - Input Array Is Sorted

Approach : Two Pointers
Pattern  : Two Pointers, Sorted Array

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Since the array is sorted, use two pointers:
- If the current sum is too small, move the left pointer right.
- If the current sum is too large, move the right pointer left.
- When the sum equals the target, return the 1-based indices.

-------------------------------------------------------

*/ 

class Solution {
public:
    vector<int> twoSum(vector<int>& numbers, int target) {
        int left = 0, right = numbers.size() - 1;

        while (left < right) {
            int sum = numbers[left] + numbers[right];

            if (sum == target) {
                return {left + 1, right + 1};
            }

            if (sum < target) {
                left++;
            }

            else {
                right--;
            }
        }

        return {};
    }
};