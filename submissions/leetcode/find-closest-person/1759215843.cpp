class Solution {
public:
    int findClosest(int x, int y, int z) {
        int x_distance = abs(z-x);
        int y_distance = abs(z-y);
        if (x_distance < y_distance)
            return 1;
        else if (y_distance < x_distance)
            return 2;
        else
            return 0;
    }
};