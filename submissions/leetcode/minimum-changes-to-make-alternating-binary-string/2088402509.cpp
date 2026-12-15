/*

-------------------------------------------------------
Problem 1758. Minimum Changes To Make Alternating Binary String

Approach : Simulation
Pattern  : String

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
There are only two valid alternating binary strings:
one starting with '0' and the other starting with '1'.
Count the mismatches with both patterns and return the
minimum number of changes required.

-------------------------------------------------------

*/

class Solution {
public:
    int minOperations(string s) {
        int startWith0 = 0;
        int startWith1 = 0;

        for (int i = 0; i < s.size(); i++) {
            char expected0 = (i % 2 == 0) ? '0' : '1';
            char expected1 = (i % 2 == 0) ? '1' : '0';

            if (s[i] != expected0)
                startWith0++;

            if (s[i] != expected1)
                startWith1++;
        }

        return min(startWith0, startWith1);
    }
};