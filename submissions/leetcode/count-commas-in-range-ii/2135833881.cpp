class Solution {
public:
    long long countCommas(long long n) {
        long long nalverquito = n;

        long long ans = 0;

        for (long long x = 1000; x <= nalverquito; x *= 1000) {
            ans += nalverquito - x + 1;
        }

        return ans;
    }
};

/*
-------------------------------------------------------
Problem 3871. Count Commas in Range II

Approach : Mathematical Counting
Pattern  : Math, Number Formatting

Time      : O(log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Every number >= 1000 contributes one comma.

Every number >= 1000000 contributes another comma,
and every number >= 1000000000 contributes another.

For each threshold x = 1000, 1000000, 1000000000, ...,
there are n - x + 1 numbers that contribute one comma.

-------------------------------------------------------
*/
