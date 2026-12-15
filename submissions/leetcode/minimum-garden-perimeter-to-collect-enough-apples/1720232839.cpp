class Solution {
public:
    long long minimumPerimeter(long long neededApples) {
        long appleCount = 0;
        long length = 1;
        while (appleCount < neededApples) {
            appleCount += 12 * pow(length,2);
            length++;
        }
        return 8 * (length-1);
    }
};