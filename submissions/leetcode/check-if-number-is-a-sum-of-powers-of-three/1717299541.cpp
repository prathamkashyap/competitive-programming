class Solution {
public:
    bool checkPowersOfThree(int n) {
        int l = 1, last=1, curr = 1;
        if (n==1) return true;
        while (n!=0) {
            while (3*l <= n) {
            l *= 3;
            curr = l;
            }
            n -= l;
            if (last == curr) return false;
            last = curr;
            curr = 0;
            l=1;
        }
        return true;
    }
};