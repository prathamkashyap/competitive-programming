class Solution {
public:
    bool isPalindrome(int x) {
        if(x < 0 || (x % 10 == 0 && x != 0)) return false;
        int reversedHalf = 0;
        while(x > reversedHalf ){
            reversedHalf = reversedHalf * 10 + x % 10;
            x /= 10;
        }
        return x == reversedHalf || x == reversedHalf / 10;
    }
};

/*
-------------------------------------------------------
Problem 9. Palindrome Number

Approach : Reverse Half of the Number
Pattern  : Digit Manipulation

Time      : O(log n)
Aux Space : O(1)

Key Insight:
Only reverse the second half of the digits. Once the reversed
half becomes at least as large as the remaining half, compare
the two halves.

For even digits:
    x == reversedHalf

For odd digits:
    x == reversedHalf / 10

-------------------------------------------------------
*/