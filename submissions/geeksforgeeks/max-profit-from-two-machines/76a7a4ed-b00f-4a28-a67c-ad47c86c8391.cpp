class Solution {
public:
    int maxProfit(int x, int y, vector<int>& a, vector<int>& b) {
        int n = a.size();

        vector<int> diff(n);
        long long profit = 0;

        for (int i = 0; i < n; i++) {
            profit += b[i];
            diff[i] = a[i] - b[i];
        }

        sort(diff.rbegin(), diff.rend());

        int minA = max(0, n - y);
        int maxA = min(x, n);

        long long curr = profit;

        for (int i = 0; i < minA; i++) {
            curr += diff[i];
        }

        long long ans = curr;

        for (int i = minA; i < maxA; i++) {
            curr += diff[i];
            ans = max(ans, curr);
        }

        return static_cast<int>(ans);
    }
};