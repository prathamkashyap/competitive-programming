class Solution {
public:
    int numOfWays(int n, int m) {
        long long cells = 1LL * n * m;

        // Total ordered placements on distinct squares
        long long total = cells * (cells - 1);

        // Subtract placements where the knights attack each other
        long long attacking = 0;

        if (n >= 2 && m >= 3)
            attacking += 4LL * (n - 1) * (m - 2);

        if (n >= 3 && m >= 2)
            attacking += 4LL * (n - 2) * (m - 1);

        return (int)(total - attacking);
    }
};