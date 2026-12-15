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