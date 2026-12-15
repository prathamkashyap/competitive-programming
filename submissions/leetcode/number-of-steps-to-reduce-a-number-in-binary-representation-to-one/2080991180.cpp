/*

-------------------------------------------------------
Problem 1404. Number of Steps to Reduce a Number in
Binary Representation to One

Approach : Reverse Simulation
Pattern  : String, Simulation

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Traverse the binary string from right to left while
maintaining a carry. At each bit, determine its effective
value after considering the carry:
- If the effective bit is 0, one division operation.
- If the effective bit is 1, one addition followed by one
  division, and the carry becomes 1.
The most significant bit is handled separately.

-------------------------------------------------------

*/

class Solution {
public:
    int numSteps(string s) {
        int steps = 0;
        int carry = 0;
        int n = s.size();

        for (int i = n-1; i > 0; i--) {
            int bit = (s[i] - '0') + carry;

            if (bit == 1) {
                steps += 2;
                carry = 1;
            } else {
                steps += 1;
            }
        }

        return steps + carry;
    }
};