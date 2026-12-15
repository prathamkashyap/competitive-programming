class Solution {
public:
    bool reorderedPowerOf2(int n) {
        string original = to_string(n);
        sort(original.begin(), original.end());
        for (int i = 0; i < 31; ++i) {
            int pow2 = 1 << i;
            string p = to_string(pow2);
            sort(p.begin(), p.end());
            if (p == original) return true;
        }
        return false;
    }
};