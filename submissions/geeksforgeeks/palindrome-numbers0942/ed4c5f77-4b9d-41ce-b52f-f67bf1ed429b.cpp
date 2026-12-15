class Solution {
public:
    bool isBinaryPalindrome(int n) {
        int reversed = 0;
        int original = n;

        while (n > 0) {
            reversed = (reversed << 1) | (n & 1);
            n >>= 1;
        }

        return reversed == original;
    }
};
