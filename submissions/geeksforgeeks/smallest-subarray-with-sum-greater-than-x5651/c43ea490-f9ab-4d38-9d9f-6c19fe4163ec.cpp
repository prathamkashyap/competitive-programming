class Solution {
public:
    int smallestSubWithSum(vector<int>& arr, int x) {
        int n = arr.size();
        int left = 0;
        int ans = n + 1;
        long long sum = 0;

        for (int right = 0; right < n; right++) {
            sum += arr[right];

            while (sum > x) {
                ans = min(ans, right - left + 1);
                sum -= arr[left];
                left++;
            }
        }

        return ans == n + 1 ? 0 : ans;
    }
};