class Solution {
public:
    int trailingZeroes(int n) {
        
        int ans = 0;

        while (n > 0) {
            n /= 5;
            ans += n;
        }

        return ans;
    }
};

/*
-------------------------------------------------------
Problem 172. Factorial Trailing Zeroes

Approach : Mathematical Counting
Pattern  : Count Factors of 5

Time      : O(log₅(n))
Aux Space : O(1)

Key Insight:
A trailing zero is produced by a factor pair (2, 5).
Since factorials contain more factors of 2 than 5,
the number of trailing zeroes is determined by the
number of factors of 5.

For n!, count:
    floor(n/5) + floor(n/25) + floor(n/125) + ...

Each division counts another power of 5 contributed
by the multiples of 5, 25, 125, etc.

-------------------------------------------------------
*/