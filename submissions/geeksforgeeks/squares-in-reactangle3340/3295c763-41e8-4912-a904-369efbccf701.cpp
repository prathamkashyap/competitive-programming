class Solution {
public:
    int minSquares(int n, int m) {
        long long ans = 0;

        while (n > 0 && m > 0) {
            if (n < m)
                swap(n, m);

            ans += n / m;
            n %= m;
        }

        return (int)ans;
    }
};