class Solution {
public:
    bool isPerfectSquare(int num) {
        int n1 = sqrt(num);
        double n2 = sqrt(num);
        if (n1 == n2) return true;
        return false;
    }
};