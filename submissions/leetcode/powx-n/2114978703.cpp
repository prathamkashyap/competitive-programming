/*
-------------------------------------------------------
Problem 50. Pow(x, n)

Approach : Binary Exponentiation
Pattern  : Divide and Conquer, Bit Manipulation

Time      : O(log n)
Aux Space : O(1)

Key Insight:
Instead of multiplying x by itself n times, repeatedly
square the base and halve the exponent.

If n is odd:
    multiply the result by the current base.

If n is even:
    square the base and divide n by 2.

For negative powers:
    x^(-n) = 1 / x^n

Use long long for the exponent because INT_MIN cannot
be directly negated as an int.

-------------------------------------------------------
*/

class Solution {
public:
    double myPow(double x, int n) {
        long long exp = n;

        if (exp < 0) {
            x = 1 / x;
            exp = -exp;
        }

        double result = 1.0;

        while (exp > 0) {
            if (exp % 2 == 1)
                result *= x;

            x *= x;
            exp /= 2;
        }

        return result;
    }
};