/*

-------------------------------------------------------
Problem 3536. Maximum Product of Two Digits

Approach : Single Pass
Pattern  : Math

Time      : O(log n)
Aux Space : O(1)
Output    : O(1)

Key Insight:
Traverse the digits of the number once while maintaining
the largest and second-largest digits encountered.
Their product is the maximum possible product.

-------------------------------------------------------

*/

class Solution {
public:
    int maxProduct(int n) {
        int largest = 0;
        int secondLargest = 0;

        while (n) {
            int digit = n % 10;

            if (digit > largest) {
                secondLargest = largest;
                largest = digit;
            } else if (digit > secondLargest) {
                secondLargest = digit;
            }

            n /= 10;
        }

        return largest * secondLargest;
    }
};