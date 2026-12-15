class Solution {
public:
    int digitProduct(int num) {
        int product = 1;

        while (num > 0) {
            product *= (num % 10);
            num /= 10;
        }

        return product;
    }

    int smallestNumber(int n, int t) {
        while (true) {
            if (digitProduct(n) % t == 0)
                return n;
            n++;
        }
    }
};


/*

-------------------------------------------------------
Problem 3345. Smallest Divisible Digit Product I

Approach : Brute Force
Pattern  : Math

Time      : O(k · log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Starting from n, repeatedly compute the product of the
digits of the current number. The first number whose
digit product is divisible by t is the answer.

-------------------------------------------------------

*/