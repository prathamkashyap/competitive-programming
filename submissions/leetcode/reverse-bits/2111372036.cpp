class Solution {
public:
    int reverseBits(int n) {
        int reversed_num = 0;
        int bit = 0;
        for (int i=0; i<32; i++) {
            bit = (n >> i) & 1;
            reversed_num |= (bit << (31 - i));
        }
        return reversed_num;
    }
};

/*
-------------------------------------------------------
Problem 190. Reverse Bits

Approach : Bit Manipulation
Pattern  : Bit Extraction and Placement

Time      : O(32) = O(1)
Aux Space : O(1)

Key Insight:
Extract each bit from the original 32-bit integer and place
it at the mirrored position in the result. Bit i becomes
bit (31 - i).
-------------------------------------------------------
*/

// // Method 2
// class Solution {
// public:
//     int reverseBits(int n) {
//         int ans = 0;

//         for (int i = 0; i < 32; i++) {
//             ans = (ans << 1) | (n & 1);
//             n >>= 1;
//         }

//         return ans;
//     }
// };