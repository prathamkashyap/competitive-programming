class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int ans = 0;

        for (int num : nums) {
            ans ^= num;
        }

        return ans;
    }
};

/*
-------------------------------------------------------
Problem 136. Single Number

Approach : Bit Manipulation
Pattern  : XOR

Time      : O(n)
Aux Space : O(1)

Key Insight:
XOR cancels equal numbers because x ^ x = 0. Since every
number except one appears twice, all duplicate pairs cancel
out and the remaining XOR is the unique number.
-------------------------------------------------------
*/