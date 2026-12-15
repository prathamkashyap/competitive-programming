/*
-------------------------------------------------------
Problem 1318. Minimum Flips to Make a OR b Equal to c

Approach : Bit Manipulation
Pattern  : Bit Manipulation, Greedy

Time      : O(31)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Process each bit independently.

If the corresponding bit of c is 0:
    Both bits of a and b must be 0.
    Therefore, add aBit + bBit flips.

If the corresponding bit of c is 1:
    At least one of aBit or bBit must be 1.
    If both are 0, one flip is required.

Sum the required flips over all bit positions.

-------------------------------------------------------
*/

class Solution {
public:
    int minFlips(int a, int b, int c) {
        int ans = 0;

        for (int i = 0; i < 31; i++) {
            int aBit = (a >> i) & 1;
            int bBit = (b >> i) & 1;
            int cBit = (c >> i) & 1;

            if (cBit == 0) {
                ans += aBit + bBit;
            }
            else {
                if (aBit == 0 && bBit == 0)
                    ans++;
            }
        }

        return ans;
    }
};