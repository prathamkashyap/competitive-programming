class Solution {
public:
    int rangeBitwiseAnd(int left, int right) {
        int shift = 0;

        while (left != right) {
            left >>= 1;
            right >>= 1;
            shift++;
        }

        return left << shift;
    }
};

/*
-------------------------------------------------------
Problem 201. Bitwise AND of Numbers Range

Approach : Bit Manipulation
Pattern  : Common Binary Prefix

Time      : O(32) = O(1)
Aux Space : O(1)

Key Insight:
Only the common binary prefix of left and right can remain
set in the AND of every number in the range. Remove the
differing suffix by shifting both numbers right, then restore
the common prefix by shifting left.

-------------------------------------------------------
*/