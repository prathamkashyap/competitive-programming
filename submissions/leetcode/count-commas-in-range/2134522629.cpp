class Solution {
public:
    int countCommas(int n) {
        return max(0, n - 999);
    }
};

/*
-------------------------------------------------------
Problem 3870. Count Commas in Range

Approach : Math
Pattern  : Counting / Number Formatting

Time      : O(1)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Numbers from 1 to 999 contain no commas.

Because n <= 10^5, every number from 1000 to n
contains exactly one comma.

Thus, the answer is:

    max(0, n - 999)

-------------------------------------------------------
*/