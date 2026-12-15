class Solution {
public:
    int minTime(int n, int s1, int s2) {
        long long low = 0;
        long long high = 1LL * n * min(s1, s2);

        while (low < high) {
            long long mid = low + (high - low) / 2;

            long long scanned = mid / s1 + mid / s2;

            if (scanned >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return static_cast<int>(low);
    }
};