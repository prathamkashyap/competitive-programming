class Solution {
public:
    int maxPackages(vector<int>& arr, int totalTime) {
        int n = arr.size();
        int k = min(totalTime, n);

        int sum = 0, ans = 0;

        for (int i = 0; i < k; i++)
            sum += arr[i];

        ans = sum;

        for (int i = k; i < n; i++) {
            sum += arr[i] - arr[i - k];
            ans = max(ans, sum);
        }

        return ans;
    }
};