class Solution {
public:
    bool checkDivisibility(int n) {
        int original = n;
        int digitSum = 0;
        int digitProduct = 1;

        while (n > 0) {
            int digit = n % 10;

            digitSum += digit;
            digitProduct *= digit;

            n /= 10;
        }

        return original % (digitSum + digitProduct) == 0;
    }
};

/*
-------------------------------------------------------
Problem 3622. Check Divisibility by Digit Sum and Product

Approach : Digit Manipulation
Pattern  : Extract Digits

Time      : O(log n)
Aux Space : O(1)

Key Insight:
Extract each digit using:

    digit = n % 10

Then remove the last digit using:

    n /= 10

Maintain the digit sum and digit product while
traversing all digits.

Finally, check whether the original number is divisible
by:

    digitSum + digitProduct

-------------------------------------------------------
*/