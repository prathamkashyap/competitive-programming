class Solution {
public:
    int findXOR(int l, int r) {
        auto xorUpto = [](int n) -> int {
            switch (n % 4) {
                case 0: return n;
                case 1: return 1;
                case 2: return n + 1;
                default: return 0;
            }
        };

        return xorUpto(r) ^ xorUpto(l - 1);
    }
};