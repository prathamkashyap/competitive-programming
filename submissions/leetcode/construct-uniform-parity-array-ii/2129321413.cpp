/*
-------------------------------------------------------
Problem 3876. Construct Uniform Parity Array II

Approach : Greedy
Pattern  : Array / Parity

Time      : O(n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
If all numbers have the same parity, the answer is true.

Otherwise, we must make all elements odd. Every even
element needs to subtract a smaller odd element so that

    even - odd = odd

Thus, a mixed-parity array is possible exactly when the
smallest odd number is smaller than the smallest even
number.

-------------------------------------------------------
*/

class Solution {
public:
    bool uniformArray(vector<int>& nums1) {
        int minOdd = INT_MAX;
        int minEven = INT_MAX;

        for (int num : nums1) {
            if (num % 2 == 0)
                minEven = min(minEven, num);
            else
                minOdd = min(minOdd, num);
        }

        if (minOdd == INT_MAX || minEven == INT_MAX)
            return true;

        return minOdd < minEven;
    }
};