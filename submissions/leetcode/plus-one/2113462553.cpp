class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        int size = digits.size();

        for (int i=size-1; i>=0; --i) {
            if (digits[i] < 9) {
                digits[i]++;
                return digits;
            }
            digits[i] = 0;
        }
        digits.insert(digits.begin(), 1);
        return digits;
    }
};

/*
-------------------------------------------------------
Problem 66. Plus One

Approach : Carry Propagation
Pattern  : Array, Digit Manipulation

Time      : O(n)
Aux Space : O(1)

Key Insight:
Start from the least significant digit. If it is less than 9,
simply increment it and return. If it is 9, change it to 0
and propagate the carry to the next digit.

If every digit is 9, prepend 1 to the result.

-------------------------------------------------------
*/