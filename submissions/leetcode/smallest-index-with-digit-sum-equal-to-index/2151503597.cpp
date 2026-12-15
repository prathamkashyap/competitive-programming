class Solution {
public:
    int smallestIndex(vector<int>& nums) {
        for (int i=0; i<nums.size(); i++) {
            int num = nums[i];
            int sum = 0;

            while (num > 0) {
                sum += num % 10;
                num /= 10;
            }

            if (sum == i)
                return i;
        }

        return -1;
    }
};

/*
-------------------------------------------------------
Problem 3550. Smallest Index With Digit Sum Equal to Index

Approach : Simulation
Pattern  : Array, Math

Time      : O(n * d)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Traverse the array from left to right.

For each nums[i], calculate its digit sum. If the digit
sum equals the current index i, return i immediately.

Since indices are checked in increasing order, the first
valid index is the smallest one.

-------------------------------------------------------
*/