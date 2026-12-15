class Solution {
public:
    int twoEggDrop(int n) {
        int x = 0, sum = 0;
        while (sum < n) {
            x++;
            sum += x;
        }
        return x;
    }
};