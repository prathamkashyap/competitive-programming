/*
-------------------------------------------------------
Problem 136. Single Number

Approach : Bit Manipulation
Pattern  : XOR

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
XOR has two important properties:

    x ^ x = 0
    x ^ 0 = x

Since every number except one appears exactly twice,
all duplicate pairs cancel each other when XORed.

The only number left after XORing the entire array
is the single number.

-------------------------------------------------------
*/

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