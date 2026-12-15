class Solution {
public:
    int pairCount(int x, int y) {
        if (y % x != 0)
            return 0;

        int n = y / x;
        int count = 1;

        for (int i = 2; i * i <= n; i++) {
            if (n % i == 0) {
                count *= 2;
                while (n % i == 0)
                    n /= i;
            }
        }

        if (n > 1)
            count *= 2;

        return count;
    }
};