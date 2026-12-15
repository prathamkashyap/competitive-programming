class Solution {
public:
    int maxPeopleDefeated(int p) {
        long long low = 0, high = 100000, ans = 0;

        while (low <= high) {
            long long mid = low + (high - low) / 2;
            long long need = mid * (mid + 1) * (2 * mid + 1) / 6;

            if (need <= p) {
                ans = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return (int)ans;
    }
};