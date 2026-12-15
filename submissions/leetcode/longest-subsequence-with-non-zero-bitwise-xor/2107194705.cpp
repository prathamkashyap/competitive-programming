class Solution {
public:
    int longestSubsequence(vector<int>& nums) {
        int xr = 0;
        bool hasNonZero = false;

        for (int x : nums) {
            xr ^= x;

            if (x != 0)
                hasNonZero = true;
        }

        if (xr != 0)
            return nums.size();
        
        if(hasNonZero)
            return nums.size()-1;
        
        return 0;
    }
};

/*
-------------------------------------------------------
Problem 3702. Longest Subsequence With Non-Zero Bitwise XOR

Approach : Greedy + Bitwise XOR
Pattern  : XOR, Greedy

Time      : O(n)
Aux Space : O(1)

Key Insight:
If the XOR of the entire array is non-zero, the whole
array is the longest valid subsequence. If the total XOR
is zero but at least one element is non-zero, remove one
non-zero element; the remaining XOR becomes that element,
which is non-zero. If every element is zero, no valid
subsequence exists.

-------------------------------------------------------
*/