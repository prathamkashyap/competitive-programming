class Solution {
public:
    int hammingWeight(uint32_t n) {
        int count = 0;

        while (n) {
            n &= (n - 1);
            count++;
        }

        return count;
    }
};

/*
-------------------------------------------------------
Problem 191. Number of 1 Bits

Approach : Brian Kernighan's Algorithm
Pattern  : Bit Manipulation

Time      : O(k)
Aux Space : O(1)

where k = number of set bits in n.

Worst-case Time: O(32) = O(1)
-------------------------------------------------------
*/