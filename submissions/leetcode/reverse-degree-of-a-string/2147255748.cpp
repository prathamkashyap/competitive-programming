/*
-------------------------------------------------------
Problem 3498. Reverse Degree of a String

Approach : Simulation
Pattern  : String, Arithmetic

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
For each character:
- Find its position in the reversed alphabet.
- Multiply it by its 1-based position in the string.
- Add the result to the total.

Reversed alphabet position:
    26 - (s[i] - 'a')

-------------------------------------------------------
*/

class Solution {
public:
    int reverseDegree(string s) {
        int ans = 0;

        for (int i = 0; i < s.size(); i++) {
            int reversePos = 26 - (s[i] - 'a');
            ans += reversePos * (i + 1);
        }

        return ans;
    }
};