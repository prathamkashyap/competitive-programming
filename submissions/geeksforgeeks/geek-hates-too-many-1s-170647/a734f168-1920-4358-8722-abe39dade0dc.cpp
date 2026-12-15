class Solution {
public:
    int maxValue(int n) {
        for (int i = 30; i >= 2; i--) {
            if ((n & (1LL << i)) &&
                (n & (1LL << (i - 1))) &&
                (n & (1LL << (i - 2)))) {
                n &= ~(1LL << (i - 2));
            }
        }

        return n;
    }
};