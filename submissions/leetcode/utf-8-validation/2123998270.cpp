/*
-------------------------------------------------------
Problem 393. UTF-8 Validation

Approach : Bit Manipulation
Pattern  : Greedy / State Tracking

Time      : O(n)
Aux Space : O(1)

-------------------------------------------------------
*/

class Solution {
public:
    bool validUtf8(vector<int>& data) {
        int remaining = 0;

        for (int byte : data) {
            if (remaining > 0) {
                if ((byte >> 6) != 0b10)
                    return false;

                remaining--;
            }
            else {
                if ((byte >> 7) == 0b0) {
                    remaining = 0;
                }
                else if ((byte >> 5) == 0b110) {
                    remaining = 1;
                }
                else if ((byte >> 4) == 0b1110) {
                    remaining = 2;
                }
                else if ((byte >> 3) == 0b11110) {
                    remaining = 3;
                }
                else {
                    return false;
                }
            }
        }

        return remaining == 0;
    }
};